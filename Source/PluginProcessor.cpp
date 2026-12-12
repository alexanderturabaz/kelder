#include "PluginProcessor.h"
#include "PluginEditor.h"

using kelder::ParamDef;

KelderProcessor::KelderProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "KELDER", createLayout())
{
    for (const auto& d : kelder::paramDefs())
        rawValues.push_back (apvts.getRawParameterValue (d.id));
    applyPreset (0);
}

juce::AudioProcessorValueTreeState::ParameterLayout KelderProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    for (const auto& d : kelder::paramDefs())
    {
        const juce::ParameterID pid { d.id, 1 };
        switch (d.kind)
        {
            case kelder::PFloat:
            {
                juce::NormalisableRange<float> range (d.min, d.max);
                if (d.mid > 0.0f) range.setSkewForCentre (d.mid);
                const float span = d.max - d.min;
                const int decimals = span >= 1000.0f ? 0 : (span >= 20.0f ? 1 : (d.max <= 3.0f && d.mid > 0.0f ? 3 : 2));
                layout.add (std::make_unique<juce::AudioParameterFloat> (
                    pid, d.name, range, d.def,
                    juce::AudioParameterFloatAttributes().withStringFromValueFunction (
                        [decimals] (float v, int) { return juce::String (v, decimals); })));
                break;
            }
            case kelder::PInt:
                layout.add (std::make_unique<juce::AudioParameterInt> (pid, d.name, (int) d.min, (int) d.max, (int) d.def));
                break;
            case kelder::PChoice:
                layout.add (std::make_unique<juce::AudioParameterChoice> (
                    pid, d.name, juce::StringArray::fromTokens (d.choices, "|", ""), (int) d.def));
                break;
            case kelder::PBool:
                layout.add (std::make_unique<juce::AudioParameterBool> (pid, d.name, d.def > 0.5f));
                break;
        }
    }
    return layout;
}

void KelderProcessor::applyPreset (int index)
{
    const auto& all = kelder::presets();
    if (index < 0 || index >= (int) all.size()) return;
    const auto& preset = all[(size_t) index];

    for (const auto& d : kelder::paramDefs())
    {
        if (d.global) continue; // key, toonladder, key lock en volume blijven staan
        float value = d.def;
        for (const auto& v : preset.values)
            if (std::strcmp (v.first, d.id) == 0) value = v.second;
        if (auto* param = apvts.getParameter (d.id))
            param->setValueNotifyingHost (param->convertTo0to1 (value));
    }
    presetIndex = index;
}

void KelderProcessor::prepareToPlay (double sampleRate, int)
{
    synth.prepare ((float) sampleRate);
    keyboardState.reset();
}

bool KelderProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void KelderProcessor::handleMidi (const juce::MidiMessage& m)
{
    if (m.isNoteOn()) synth.noteOn (m.getNoteNumber(), m.getFloatVelocity());
    else if (m.isNoteOff()) synth.noteOff (m.getNoteNumber());
    else if (m.isAllNotesOff() || m.isAllSoundOff()) synth.allNotesOff();
    else if (m.isSustainPedalOn()) synth.setPedal (true);
    else if (m.isSustainPedalOff()) synth.setPedal (false);
    else if (m.isPitchWheel()) synth.setBend (((float) m.getPitchWheelValue() - 8192.0f) / 8192.0f * 2.0f);
}

void KelderProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2 || numSamples == 0) { buffer.clear(); return; }

    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);

    const auto& defs = kelder::paramDefs();
    for (size_t i = 0; i < defs.size(); ++i)
        synth.p.*(defs[i].field) = rawValues[i]->load (std::memory_order_relaxed);

    if (auto* head = getPlayHead())
        if (auto position = head->getPosition())
            if (auto bpm = position->getBpm())
                synth.p.bpm = (float) *bpm;

    float* left = buffer.getWritePointer (0);
    float* right = buffer.getWritePointer (1);

    int pos = 0;
    for (const auto meta : midi)
    {
        const int eventPos = juce::jlimit (0, numSamples, meta.samplePosition);
        if (eventPos > pos) { synth.render (left + pos, right + pos, eventPos - pos); pos = eventPos; }
        handleMidi (meta.getMessage());
    }
    if (pos < numSamples) synth.render (left + pos, right + pos, numSamples - pos);

    for (int ch = 2; ch < buffer.getNumChannels(); ++ch) buffer.clear (ch, 0, numSamples);
}

void KelderProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    state.setProperty ("preset", presetIndex.load(), nullptr);
    if (auto xml = state.createXml()) copyXmlToBinary (*xml, destData);
}

void KelderProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
    {
        auto state = juce::ValueTree::fromXml (*xml);
        if (state.isValid() && state.hasType (apvts.state.getType()))
        {
            presetIndex = juce::jlimit (0, (int) kelder::presets().size() - 1, (int) state.getProperty ("preset", 0));
            apvts.replaceState (state);
        }
    }
}

juce::AudioProcessorEditor* KelderProcessor::createEditor() { return new KelderEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new KelderProcessor(); }

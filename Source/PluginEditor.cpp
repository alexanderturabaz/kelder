#include "PluginEditor.h"

namespace
{
const juce::Colour kBackground { 0xff14151a };
const juce::Colour kPanel { 0xff1e2028 };
const juce::Colour kPanelLine { 0xff2c2f3a };
const juce::Colour kAccent { 0xffff8a3d };
const juce::Colour kText { 0xffe9e9ee };
const juce::Colour kDim { 0xff8d90a0 };

constexpr int kMargin = 12;
constexpr int kGap = 8;
constexpr int kHeaderHeight = 118;
constexpr int kRowHeight = 104;
constexpr int kKeyboardHeight = 70;
}

// ---------------------------------------------------------------- look

KelderLook::KelderLook()
{
    setColour (juce::ResizableWindow::backgroundColourId, kBackground);
    setColour (juce::Label::textColourId, kDim);
    setColour (juce::Slider::textBoxTextColourId, kText);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
    setColour (juce::ComboBox::backgroundColourId, kBackground);
    setColour (juce::ComboBox::outlineColourId, kPanelLine);
    setColour (juce::ComboBox::textColourId, kText);
    setColour (juce::ComboBox::arrowColourId, kAccent);
    setColour (juce::PopupMenu::backgroundColourId, kPanel);
    setColour (juce::PopupMenu::textColourId, kText);
    setColour (juce::PopupMenu::headerTextColourId, kAccent);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, kAccent);
    setColour (juce::PopupMenu::highlightedTextColourId, juce::Colours::black);
    setColour (juce::TextButton::buttonColourId, kBackground);
    setColour (juce::TextButton::textColourOffId, kText);
    setColour (juce::ToggleButton::textColourId, kText);
    setColour (juce::ToggleButton::tickColourId, kAccent);
    setColour (juce::ToggleButton::tickDisabledColourId, kDim);
}

void KelderLook::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height, float sliderPos,
                                   float startAngle, float endAngle, juce::Slider&)
{
    const auto area = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (4.0f);
    const float radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f;
    const auto centre = area.getCentre();
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    const float stroke = 3.0f;

    juce::Path track;
    track.addCentredArc (centre.x, centre.y, radius - stroke, radius - stroke, 0.0f, startAngle, endAngle, true);
    g.setColour (kPanelLine);
    g.strokePath (track, juce::PathStrokeType (stroke, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path value;
    value.addCentredArc (centre.x, centre.y, radius - stroke, radius - stroke, 0.0f, startAngle, angle, true);
    g.setColour (kAccent);
    g.strokePath (value, juce::PathStrokeType (stroke, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    const float knob = radius - stroke * 2.5f;
    g.setColour (kBackground.brighter (0.12f));
    g.fillEllipse (centre.x - knob, centre.y - knob, knob * 2.0f, knob * 2.0f);

    const juce::Point<float> tip (centre.x + (knob - 3.0f) * std::sin (angle), centre.y - (knob - 3.0f) * std::cos (angle));
    const juce::Point<float> inner (centre.x + knob * 0.35f * std::sin (angle), centre.y - knob * 0.35f * std::cos (angle));
    g.setColour (kText);
    g.drawLine ({ inner, tip }, 2.0f);
}

// ---------------------------------------------------------------- editor

KelderEditor::KelderEditor (KelderProcessor& p)
    : AudioProcessorEditor (&p), processor (p),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel (&look);

    keySection = makeSection ("KEY", { "root", "scale", "keyMode", "chord", "chordFollow" });

    rows.push_back ({ makeSection ("OSCILLATORS", { "waveA", "waveB", "mix", "semiB", "fineB", "unison", "detune", "spread", "sub", "noise" }),
                      makeSection ("LFO", { "lfoRate", "lfoCut", "lfoPitch" }) });
    rows.push_back ({ makeSection ("FM & PUNCH", { "fmAmt", "fmRatio", "fmDecay", "fmEnv", "pitchEnvAmt", "pitchEnvDecay" }),
                      makeSection ("AMP", { "aA", "aD", "aS", "aR", "velSens" }) });
    rows.push_back ({ makeSection ("FILTER", { "cutoff", "reso", "envAmt", "keytrack", "drive", "slope24", "fA", "fD", "fS", "fR" }),
                      makeSection ("OUTPUT", { "level", "master" }) });
    rows.push_back ({ makeSection ("EFFECTS", { "chorus", "delayMix", "delayTime", "delayFb", "reverbMix", "reverbSize" }),
                      makeSection ("VOICE", { "mono", "glide", "octave" }) });

    // Presetbrowser, gegroepeerd per stijl
    const auto& all = kelder::presets();
    juce::String lastCategory;
    for (size_t i = 0; i < all.size(); ++i)
    {
        if (lastCategory != all[i].category) { lastCategory = all[i].category; presetBox.addSectionHeading (lastCategory); }
        presetBox.addItem (all[i].name, (int) i + 1);
    }
    presetBox.setSelectedId (processor.getPresetIndex() + 1, juce::dontSendNotification);
    presetBox.onChange = [this] { processor.applyPreset (presetBox.getSelectedId() - 1); };
    prevButton.onClick = [this] { stepPreset (-1); };
    nextButton.onClick = [this] { stepPreset (1); };
    addAndMakeVisible (presetBox);
    addAndMakeVisible (prevButton);
    addAndMakeVisible (nextButton);

    keyboard.setAvailableRange (24, 96);
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, kAccent);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, kAccent.withAlpha (0.35f));
    addAndMakeVisible (keyboard);

    setSize (1000, kHeaderHeight + (int) rows.size() * (kRowHeight + kGap) + kKeyboardHeight + kMargin);
    startTimerHz (8);
}

KelderEditor::~KelderEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

KelderEditor::Control* KelderEditor::addControl (const char* id)
{
    const kelder::ParamDef* def = nullptr;
    for (const auto& d : kelder::paramDefs())
        if (std::strcmp (d.id, id) == 0) def = &d;
    jassert (def != nullptr);
    if (def == nullptr) return nullptr;

    auto control = std::make_unique<Control>();
    control->def = def;
    control->label.setText (def->name, juce::dontSendNotification);
    control->label.setJustificationType (juce::Justification::centred);
    control->label.setFont (juce::Font (juce::FontOptions (11.5f)));
    control->label.setMinimumHorizontalScale (0.7f);
    addAndMakeVisible (control->label);

    if (def->kind == kelder::PChoice)
    {
        auto box = std::make_unique<juce::ComboBox>();
        box->addItemList (juce::StringArray::fromTokens (def->choices, "|", ""), 1);
        control->comboAttachment = std::make_unique<APVTS::ComboBoxAttachment> (processor.apvts, def->id, *box);
        control->component = std::move (box);
    }
    else if (def->kind == kelder::PBool)
    {
        auto button = std::make_unique<juce::ToggleButton> ("On");
        control->buttonAttachment = std::make_unique<APVTS::ButtonAttachment> (processor.apvts, def->id, *button);
        control->component = std::move (button);
    }
    else
    {
        auto slider = std::make_unique<juce::Slider> (juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow);
        slider->setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        slider->setColour (juce::Slider::textBoxTextColourId, kText);
        slider->setTextBoxStyle (juce::Slider::TextBoxBelow, false, 64, 15);
        control->sliderAttachment = std::make_unique<APVTS::SliderAttachment> (processor.apvts, def->id, *slider);
        slider->setDoubleClickReturnValue (true, def->def);
        control->component = std::move (slider);
    }

    addAndMakeVisible (*control->component);
    controls.push_back (std::move (control));
    return controls.back().get();
}

KelderEditor::Section KelderEditor::makeSection (const juce::String& title, std::initializer_list<const char*> ids)
{
    Section s;
    s.title = title;
    for (const char* id : ids)
        if (auto* c = addControl (id)) s.controls.push_back (c);
    return s;
}

void KelderEditor::placeControl (Control& c, juce::Rectangle<int> cell)
{
    c.label.setBounds (cell.removeFromTop (16));
    if (c.def->kind == kelder::PChoice)
        c.component->setBounds (cell.withSizeKeepingCentre (cell.getWidth() - 6, 24));
    else if (c.def->kind == kelder::PBool)
        c.component->setBounds (cell.withSizeKeepingCentre (juce::jmin (cell.getWidth() - 4, 56), 24));
    else
        c.component->setBounds (cell.reduced (2, 0));
}

void KelderEditor::resized()
{
    const int width = getWidth();

    // Kop: titel + presets op regel 1, key-balk op regel 2
    presetBox.setBounds (300, 14, 330, 28);
    prevButton.setBounds (264, 14, 30, 28);
    nextButton.setBounds (636, 14, 30, 28);

    keySection.bounds = { kMargin, 52, width - 2 * kMargin, 58 };
    {
        auto area = keySection.bounds.reduced (8, 4);
        area.removeFromLeft (54); // ruimte voor de titel "KEY"
        const int cellWidth = area.getWidth() / (int) keySection.controls.size();
        for (auto* c : keySection.controls) placeControl (*c, area.removeFromLeft (cellWidth).reduced (4, 2));
    }

    int y = kHeaderHeight;
    for (auto& row : rows)
    {
        // Elke rij rekent met 13 cellen, zodat alle knoppen even groot zijn.
        const int cellWidth = (width - 2 * kMargin - kGap) / 13;
        int x = kMargin;
        for (auto& section : row)
        {
            const int w = cellWidth * (int) section.controls.size();
            section.bounds = { x, y, w, kRowHeight };
            auto area = section.bounds.withTrimmedTop (20).reduced (2, 2);
            for (auto* c : section.controls) placeControl (*c, area.removeFromLeft (cellWidth).reduced (1, 0));
            x += w + kGap;
        }
        y += kRowHeight + kGap;
    }

    keyboard.setKeyWidth ((float) (width - 2 * kMargin) / 43.0f); // 6 octaven + C = 43 witte toetsen
    keyboard.setBounds (kMargin, y, width - 2 * kMargin, kKeyboardHeight);
}

void KelderEditor::paint (juce::Graphics& g)
{
    g.fillAll (kBackground);

    g.setColour (kText);
    g.setFont (juce::Font (juce::FontOptions (26.0f, juce::Font::bold)));
    g.drawText ("KELDER", kMargin + 4, 10, 160, 34, juce::Justification::centredLeft);
    g.setColour (kDim);
    g.setFont (juce::Font (juce::FontOptions (12.0f)));
    g.drawText ("house bass & stab synth", 118, 18, 150, 20, juce::Justification::centredLeft);

    auto drawPanel = [&g] (const Section& s, bool titleLeft)
    {
        const auto r = s.bounds.toFloat();
        g.setColour (kPanel);
        g.fillRoundedRectangle (r, 6.0f);
        g.setColour (kPanelLine);
        g.drawRoundedRectangle (r.reduced (0.5f), 6.0f, 1.0f);
        g.setColour (kAccent);
        g.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        if (titleLeft) g.drawText (s.title, s.bounds.getX() + 14, s.bounds.getY(), 50, s.bounds.getHeight(), juce::Justification::centredLeft);
        else g.drawText (s.title, s.bounds.getX() + 10, s.bounds.getY() + 4, s.bounds.getWidth() - 20, 16, juce::Justification::centredLeft);
    };

    drawPanel (keySection, true);
    for (const auto& row : rows)
        for (const auto& section : row) drawPanel (section, false);
}

void KelderEditor::stepPreset (int delta)
{
    const int count = (int) kelder::presets().size();
    const int next = (processor.getPresetIndex() + delta + count) % count;
    presetBox.setSelectedId (next + 1, juce::sendNotificationSync);
}

void KelderEditor::timerCallback()
{
    const int id = processor.getPresetIndex() + 1;
    if (presetBox.getSelectedId() != id) presetBox.setSelectedId (id, juce::dontSendNotification);
}

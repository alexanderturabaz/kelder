#pragma once

#include "PluginProcessor.h"

class KelderLook : public juce::LookAndFeel_V4
{
public:
    KelderLook();
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height, float sliderPos,
                           float rotaryStartAngle, float rotaryEndAngle, juce::Slider&) override;
};

class KelderEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit KelderEditor (KelderProcessor&);
    ~KelderEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using APVTS = juce::AudioProcessorValueTreeState;

    struct Control
    {
        const kelder::ParamDef* def = nullptr;
        juce::Label label;
        std::unique_ptr<juce::Component> component;
        std::unique_ptr<APVTS::SliderAttachment> sliderAttachment;
        std::unique_ptr<APVTS::ComboBoxAttachment> comboAttachment;
        std::unique_ptr<APVTS::ButtonAttachment> buttonAttachment;
    };

    struct Section
    {
        juce::String title;
        std::vector<Control*> controls;
        juce::Rectangle<int> bounds;
    };

    Control* addControl (const char* id);
    Section makeSection (const juce::String& title, std::initializer_list<const char*> ids);
    void placeControl (Control&, juce::Rectangle<int> cell);
    void timerCallback() override;
    void stepPreset (int delta);

    KelderProcessor& processor;
    KelderLook look;

    std::vector<std::unique_ptr<Control>> controls;
    std::vector<std::vector<Section>> rows;
    Section keySection;

    juce::ComboBox presetBox;
    juce::TextButton prevButton { "<" }, nextButton { ">" };
    juce::MidiKeyboardComponent keyboard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KelderEditor)
};

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "DarkLookAndFeel.h"

class PluginEditor : public juce::AudioProcessorEditor,
                     private juce::Timer
{
public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    PluginProcessor& processorRef;

    DarkLookAndFeel darkLookAndFeel;

    // UI Components
    juce::Label titleLabel;
    juce::TextButton adlibButton;
    juce::Slider autoTuneSlider;
    juce::Slider reverbSlider;
    juce::Label autoTuneLabel;
    juce::Label reverbLabel;

    // Parameter attachments
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> autoTuneAttachment;
    std::unique_ptr<SliderAttachment> reverbAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

#pragma once

#include <JuceHeader.h>

class DarkLookAndFeel : public juce::LookAndFeel_V4
{
public:
    DarkLookAndFeel();
    ~DarkLookAndFeel() override = default;

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider& slider) override;

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour& backgroundColour,
                              bool shouldDrawButtonAsHighlighted,
                              bool shouldDrawButtonAsDown) override;

    void drawButtonText(juce::Graphics& g, juce::TextButton& button,
                        bool shouldDrawButtonAsHighlighted,
                        bool shouldDrawButtonAsDown) override;

private:
    juce::Colour neonGreen { 0xff00ff00 };
    juce::Colour darkBackground { 0xff0a0a0a };
    juce::Colour darkGrey { 0xff1a1a1a };
    juce::Colour mediumGrey { 0xff2a2a2a };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DarkLookAndFeel)
};

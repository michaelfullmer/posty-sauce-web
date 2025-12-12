#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PostMaloneLookAndFeel : public juce::LookAndFeel_V4
{
public:
    PostMaloneLookAndFeel()
    {
        setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0xff0f0f0f));
        setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff00ff00));
        setColour(juce::Slider::thumbColourId, juce::Colour(0xff00ff00));
        setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff1a1a1a));
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPosProportional, float rotaryStartAngle,
                          float rotaryEndAngle, juce::Slider&) override
    {
        auto radius = (float)juce::jmin(width / 2, height / 2) - 8.0f;
        auto centreX = (float)x + (float)width * 0.5f;
        auto centreY = (float)y + (float)height * 0.5f;
        auto rx = centreX - radius;
        auto ry = centreY - radius;
        auto rw = radius * 2.0f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        g.setColour(juce::Colour(0xff1a1a1a));
        g.fillEllipse(rx, ry, rw, rw);

        juce::Path backgroundArc;
        backgroundArc.addCentredArc(centreX, centreY, radius * 0.75f, radius * 0.75f, 0.0f,
                                     rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(juce::Colour(0xff2a2a2a));
        g.strokePath(backgroundArc, juce::PathStrokeType(4.0f));

        if (sliderPosProportional > 0.0f)
        {
            juce::Path valueArc;
            valueArc.addCentredArc(centreX, centreY, radius * 0.75f, radius * 0.75f, 0.0f,
                                   rotaryStartAngle, angle, true);
            g.setColour(juce::Colour(0xff00ff88).withAlpha(0.3f));
            g.strokePath(valueArc, juce::PathStrokeType(8.0f));
            g.setColour(juce::Colour(0xff00ff88));
            g.strokePath(valueArc, juce::PathStrokeType(4.0f));
        }

        juce::Path pointer;
        auto pointerLength = radius * 0.5f;
        pointer.addRoundedRectangle(-2.0f, -radius * 0.65f, 4.0f, pointerLength, 2.0f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.setColour(juce::Colour(0xff00ff88));
        g.fillPath(pointer);

        g.setColour(juce::Colour(0xff0a0a0a));
        g.fillEllipse(centreX - 5.0f, centreY - 5.0f, 10.0f, 10.0f);
    }

    void drawButtonBackground(juce::Graphics& g, juce::Button& button,
                              const juce::Colour&, bool isHighlighted, bool isDown) override
    {
        auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
        auto onColour = button.findColour(juce::TextButton::buttonOnColourId);
        auto textOffColour = button.findColour(juce::TextButton::textColourOffId);

        if (isDown || button.getToggleState())
        {
            g.setColour(onColour.withAlpha(0.15f));
            g.fillRoundedRectangle(bounds.expanded(6.0f), 14.0f);
            g.setColour(onColour.withAlpha(0.3f));
            g.fillRoundedRectangle(bounds.expanded(3.0f), 11.0f);
            g.setColour(onColour);
            g.fillRoundedRectangle(bounds, 8.0f);
        }
        else
        {
            if (isHighlighted)
            {
                g.setColour(textOffColour.withAlpha(0.1f));
                g.fillRoundedRectangle(bounds.expanded(2.0f), 10.0f);
            }
            g.setColour(juce::Colour(0xff1a1a1a));
            g.fillRoundedRectangle(bounds, 8.0f);
            g.setColour(textOffColour.withAlpha(0.6f));
            g.drawRoundedRectangle(bounds, 8.0f, 2.0f);
        }
    }

    void drawButtonText(juce::Graphics& g, juce::TextButton& button,
                        bool, bool isDown) override
    {
        g.setFont(juce::Font(28.0f, juce::Font::bold));

        if (isDown || button.getToggleState())
            g.setColour(button.findColour(juce::TextButton::textColourOnId));
        else
            g.setColour(button.findColour(juce::TextButton::textColourOffId));

        g.drawText(button.getButtonText(), button.getLocalBounds(), juce::Justification::centred);
    }
};

class PluginEditor : public juce::AudioProcessorEditor,
                     private juce::Timer
{
public:
    PluginEditor(PluginProcessor&);
    ~PluginEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    PluginProcessor& processorRef;
    PostMaloneLookAndFeel postLookAndFeel;

    juce::Image smokeskullImage;

    juce::TextButton adlibButton { "AD-LIB" };
    juce::TextButton rockstarButton { "ROCKSTAR MODE" };
    juce::TextButton travisButton { "IT'S LIT" };

    juce::Slider autoTuneKnob;
    juce::Slider reverbKnob;
    juce::Slider formantKnob;
    juce::Slider glideKnob;

    juce::Label titleLabel     { {}, "POST MALONE" };
    juce::Label autoTuneLabel  { {}, "AUTO-TUNE" };
    juce::Label reverbLabel    { {}, "REVERB" };
    juce::Label formantLabel   { {}, "FORMANT" };
    juce::Label glideLabel     { {}, "GLIDE ms" };

    std::unique_ptr<juce::SliderParameterAttachment> autoTuneAttach;
    std::unique_ptr<juce::SliderParameterAttachment> reverbAttach;
    std::unique_ptr<juce::SliderParameterAttachment> formantAttach;
    std::unique_ptr<juce::SliderParameterAttachment> glideAttach;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

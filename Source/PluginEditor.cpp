#include "PluginEditor.h"

PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(520, 860);
    setLookAndFeel(&postLookAndFeel);

    smokeskullImage = juce::ImageFileFormat::loadFrom(juce::File(juce::File::getCurrentWorkingDirectory().getChildFile("smokeskull.png")));

    addAndMakeVisible(titleLabel);
    titleLabel.setFont(juce::Font(52.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00ff88));
    titleLabel.setJustificationType(juce::Justification::centred);

    addAndMakeVisible(adlibButton);
    adlibButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    adlibButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00ff00));
    adlibButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xff00ff88));
    adlibButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    adlibButton.onClick = [this] { processorRef.triggerAdlib(); };

    addAndMakeVisible(rockstarButton);
    rockstarButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    rockstarButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffff0055));
    rockstarButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffff5555));
    rockstarButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
    rockstarButton.onClick = [this] { processorRef.activateRockstarMode(); };

    addAndMakeVisible(travisButton);
    travisButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    travisButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffff00ff));
    travisButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffaa00ff));
    travisButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    travisButton.onClick = [this] { processorRef.activateTravisMode(); };

    auto addKnob = [&](juce::Slider& s, juce::Label& l, const juce::String& text)
    {
        addAndMakeVisible(s);
        addAndMakeVisible(l);
        s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
        l.setText(text, juce::dontSendNotification);
        l.setJustificationType(juce::Justification::centred);
        l.setColour(juce::Label::textColourId, juce::Colour(0xff00ff88));
        l.setFont(juce::Font(16.0f, juce::Font::bold));
    };

    addKnob(autoTuneKnob, autoTuneLabel, "AUTO-TUNE");
    addKnob(reverbKnob, reverbLabel, "REVERB");
    addKnob(formantKnob, formantLabel, "FORMANT");
    addKnob(glideKnob, glideLabel, "GLIDE ms");

    autoTuneAttach = std::make_unique<juce::SliderParameterAttachment>(*p.autoTuneAmt, autoTuneKnob, nullptr);
    reverbAttach = std::make_unique<juce::SliderParameterAttachment>(*p.reverbMix, reverbKnob, nullptr);
    formantAttach = std::make_unique<juce::SliderParameterAttachment>(*p.formant, formantKnob, nullptr);
    glideAttach = std::make_unique<juce::SliderParameterAttachment>(*p.glideTime, glideKnob, nullptr);

    startTimerHz(30);
}

PluginEditor::~PluginEditor()
{
    setLookAndFeel(nullptr);
}

void PluginEditor::timerCallback()
{
    adlibButton.setToggleState(processorRef.isAdlibActive(), juce::dontSendNotification);
    rockstarButton.setToggleState(processorRef.isRockstarModeActive(), juce::dontSendNotification);
    travisButton.setToggleState(processorRef.isTravisModeActive(), juce::dontSendNotification);
    repaint();
}

void PluginEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::black);

    float pulse = 0.5f + 0.5f * (0.5f + 0.5f * std::sin(juce::Time::getMillisecondCounterHiRes() * 0.001));
    g.setOpacity(0.88f + 0.12f * pulse);

    if (smokeskullImage.isValid())
        g.drawImageTransformed(smokeskullImage,
                               juce::AffineTransform::scale(getWidth() / (float)smokeskullImage.getWidth() * 1.1f,
                                                            getHeight() / (float)smokeskullImage.getHeight() * 1.1f)
                               .translated(getWidth() * 0.05f * std::sin(juce::Time::getMillisecondCounterHiRes() * 0.0008f), 0));

    g.setOpacity(1.0f);
}

void PluginEditor::resized()
{
    auto area = getLocalBounds().reduced(30);

    titleLabel.setBounds(area.removeFromTop(80));
    area.removeFromTop(10);

    adlibButton.setBounds(area.removeFromTop(70).reduced(60, 0));
    area.removeFromTop(8);
    rockstarButton.setBounds(area.removeFromTop(55).reduced(80, 0));
    area.removeFromTop(8);
    travisButton.setBounds(area.removeFromTop(55).reduced(80, 0));
    area.removeFromTop(15);

    auto knobArea = area;
    int knobSize = 100;
    int labelHeight = 25;
    int itemHeight = knobSize + labelHeight + 10;

    auto row1 = knobArea.removeFromTop(itemHeight);
    auto leftKnob = row1.removeFromLeft(row1.getWidth() / 2);
    auto rightKnob = row1;

    autoTuneKnob.setBounds(leftKnob.removeFromTop(knobSize).reduced(20, 0));
    autoTuneLabel.setBounds(leftKnob.removeFromTop(labelHeight));

    reverbKnob.setBounds(rightKnob.removeFromTop(knobSize).reduced(20, 0));
    reverbLabel.setBounds(rightKnob.removeFromTop(labelHeight));

    knobArea.removeFromTop(20);

    auto row2 = knobArea.removeFromTop(itemHeight);
    leftKnob = row2.removeFromLeft(row2.getWidth() / 2);
    rightKnob = row2;

    formantKnob.setBounds(leftKnob.removeFromTop(knobSize).reduced(20, 0));
    formantLabel.setBounds(leftKnob.removeFromTop(labelHeight));

    glideKnob.setBounds(rightKnob.removeFromTop(knobSize).reduced(20, 0));
    glideLabel.setBounds(rightKnob.removeFromTop(labelHeight));
}

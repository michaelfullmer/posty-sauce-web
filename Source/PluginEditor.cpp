#include "PluginEditor.h"

PluginEditor::PluginEditor(PluginProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p)
{
    setSize(480, 640);
    setLookAndFeel(&darkLookAndFeel);

    // Title label
    addAndMakeVisible(titleLabel);
    titleLabel.setText("POST MALONE", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(juce::FontOptions().withHeight(48.0f).withStyle("Bold")));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00ff00));
    titleLabel.setJustificationType(juce::Justification::centred);

    // AD-LIB button
    addAndMakeVisible(adlibButton);
    adlibButton.setButtonText("AD-LIB");
    adlibButton.setColour(juce::TextButton::buttonColourId, juce::Colours::transparentBlack);
    adlibButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff00ff00).withAlpha(0.8f));
    adlibButton.onClick = [this] { processorRef.triggerAdlib(); };

    // Auto-Tune slider
    addAndMakeVisible(autoTuneSlider);
    autoTuneSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    autoTuneSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    autoTuneAttachment = std::make_unique<SliderAttachment>(processorRef.parameters, "AUTOTUNE", autoTuneSlider);

    addAndMakeVisible(autoTuneLabel);
    autoTuneLabel.setText("AUTO-TUNE", juce::dontSendNotification);
    autoTuneLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f).withStyle("Bold")));
    autoTuneLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00ff00));
    autoTuneLabel.setJustificationType(juce::Justification::centred);

    // Reverb slider
    addAndMakeVisible(reverbSlider);
    reverbSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    reverbSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    reverbAttachment = std::make_unique<SliderAttachment>(processorRef.parameters, "REVERB", reverbSlider);

    addAndMakeVisible(reverbLabel);
    reverbLabel.setText("REVERB", juce::dontSendNotification);
    reverbLabel.setFont(juce::Font(juce::FontOptions().withHeight(14.0f).withStyle("Bold")));
    reverbLabel.setColour(juce::Label::textColourId, juce::Colour(0xff00ff00));
    reverbLabel.setJustificationType(juce::Justification::centred);

    // Start timer for button animation
    startTimerHz(30);
}

PluginEditor::~PluginEditor()
{
    setLookAndFeel(nullptr);
}

void PluginEditor::timerCallback()
{
    // Update button state based on ad-lib activity
    adlibButton.setToggleState(processorRef.isAdlibActive(), juce::dontSendNotification);
    repaint();
}

void PluginEditor::paint(juce::Graphics& g)
{
    // Fill background with dark color
    g.fillAll(juce::Colour(0xff0a0a0a));

    // Add subtle gradient overlay
    juce::ColourGradient gradient(juce::Colour(0xff1a1a1a), 0.0f, 0.0f,
                                   juce::Colour(0xff0a0a0a), 0.0f, (float)getHeight(), false);
    g.setGradientFill(gradient);
    g.fillRect(getLocalBounds());

    // Draw subtle border glow
    g.setColour(juce::Colour(0xff00ff00).withAlpha(0.1f));
    g.drawRect(getLocalBounds().toFloat(), 2.0f);
}

void PluginEditor::resized()
{
    auto r = getLocalBounds().reduced(20);

    // Title at top
    titleLabel.setBounds(r.removeFromTop(80));

    r.removeFromTop(20); // spacing

    // AD-LIB button
    adlibButton.setBounds(r.removeFromTop(100).reduced(80, 0));

    r.removeFromTop(40); // spacing

    // Knobs area
    auto knobArea = r.removeFromTop(180);
    auto knobWidth = knobArea.getWidth() / 2;

    // Auto-Tune knob and label
    auto autoTuneArea = knobArea.removeFromLeft(knobWidth);
    autoTuneSlider.setBounds(autoTuneArea.removeFromTop(140).reduced(20));
    autoTuneLabel.setBounds(autoTuneArea);

    // Reverb knob and label
    reverbSlider.setBounds(knobArea.removeFromTop(140).reduced(20));
    reverbLabel.setBounds(knobArea);
}

#include "DarkLookAndFeel.h"

DarkLookAndFeel::DarkLookAndFeel()
{
    // Set default colours
    setColour(juce::Slider::rotarySliderFillColourId, neonGreen);
    setColour(juce::Slider::rotarySliderOutlineColourId, darkGrey);
    setColour(juce::Slider::thumbColourId, neonGreen);

    setColour(juce::TextButton::buttonColourId, darkGrey);
    setColour(juce::TextButton::buttonOnColourId, neonGreen.withAlpha(0.8f));
    setColour(juce::TextButton::textColourOnId, juce::Colours::black);
    setColour(juce::TextButton::textColourOffId, neonGreen);

    setColour(juce::Label::textColourId, neonGreen);

    setColour(juce::ResizableWindow::backgroundColourId, darkBackground);
}

void DarkLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPosProportional, float rotaryStartAngle,
                                        float rotaryEndAngle, juce::Slider& slider)
{
    juce::ignoreUnused(slider);

    auto radius = (float)juce::jmin(width / 2, height / 2) - 8.0f;
    auto centreX = (float)x + (float)width * 0.5f;
    auto centreY = (float)y + (float)height * 0.5f;
    auto rx = centreX - radius;
    auto ry = centreY - radius;
    auto rw = radius * 2.0f;
    auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // Draw outer ring (dark)
    g.setColour(darkGrey);
    g.fillEllipse(rx, ry, rw, rw);

    // Draw arc background
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(centreX, centreY, radius * 0.8f, radius * 0.8f, 0.0f,
                                 rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(mediumGrey);
    g.strokePath(backgroundArc, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));

    // Draw value arc (neon green with glow)
    if (sliderPosProportional > 0.0f)
    {
        juce::Path valueArc;
        valueArc.addCentredArc(centreX, centreY, radius * 0.8f, radius * 0.8f, 0.0f,
                               rotaryStartAngle, angle, true);

        // Glow effect
        g.setColour(neonGreen.withAlpha(0.3f));
        g.strokePath(valueArc, juce::PathStrokeType(8.0f, juce::PathStrokeType::curved,
                                                     juce::PathStrokeType::rounded));

        // Main arc
        g.setColour(neonGreen);
        g.strokePath(valueArc, juce::PathStrokeType(4.0f, juce::PathStrokeType::curved,
                                                     juce::PathStrokeType::rounded));
    }

    // Draw pointer
    juce::Path pointer;
    auto pointerLength = radius * 0.5f;
    auto pointerThickness = 3.0f;
    pointer.addRoundedRectangle(-pointerThickness * 0.5f, -radius * 0.7f,
                                 pointerThickness, pointerLength, 1.0f);
    pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));

    g.setColour(neonGreen);
    g.fillPath(pointer);

    // Center dot
    g.setColour(darkBackground);
    g.fillEllipse(centreX - 6.0f, centreY - 6.0f, 12.0f, 12.0f);
    g.setColour(neonGreen);
    g.drawEllipse(centreX - 6.0f, centreY - 6.0f, 12.0f, 12.0f, 1.5f);
}

void DarkLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& button,
                                            const juce::Colour& backgroundColour,
                                            bool shouldDrawButtonAsHighlighted,
                                            bool shouldDrawButtonAsDown)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);
    auto cornerSize = 8.0f;

    juce::Colour baseColour = backgroundColour;

    if (shouldDrawButtonAsDown || button.getToggleState())
    {
        // Glowing effect when pressed
        g.setColour(neonGreen.withAlpha(0.2f));
        g.fillRoundedRectangle(bounds.expanded(4.0f), cornerSize + 4.0f);
        g.setColour(neonGreen.withAlpha(0.4f));
        g.fillRoundedRectangle(bounds.expanded(2.0f), cornerSize + 2.0f);
        baseColour = neonGreen.withAlpha(0.8f);
    }
    else if (shouldDrawButtonAsHighlighted)
    {
        // Subtle glow on hover
        g.setColour(neonGreen.withAlpha(0.1f));
        g.fillRoundedRectangle(bounds.expanded(2.0f), cornerSize + 2.0f);
        baseColour = darkGrey.brighter(0.1f);
    }

    // Draw button background
    g.setColour(baseColour);
    g.fillRoundedRectangle(bounds, cornerSize);

    // Draw border
    g.setColour(neonGreen.withAlpha(0.6f));
    g.drawRoundedRectangle(bounds, cornerSize, 2.0f);
}

void DarkLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& button,
                                      bool shouldDrawButtonAsHighlighted,
                                      bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused(shouldDrawButtonAsHighlighted);

    auto font = juce::Font(juce::FontOptions().withHeight(24.0f).withStyle("Bold"));
    g.setFont(font);

    auto bounds = button.getLocalBounds();

    if (shouldDrawButtonAsDown || button.getToggleState())
    {
        g.setColour(juce::Colours::black);
    }
    else
    {
        g.setColour(neonGreen);
    }

    g.drawText(button.getButtonText(), bounds, juce::Justification::centred, true);
}

#pragma once

#include <JuceHeader.h>

class PluginProcessor : public juce::AudioProcessor
{
public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Ad-lib trigger function
    void triggerAdlib();
    bool isAdlibActive() const { return adlibActive.load(); }

    // Parameter tree
    juce::AudioProcessorValueTreeState parameters;

private:
    // Parameter IDs
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // DSP processors
    juce::dsp::Reverb reverb;
    juce::dsp::Reverb::Parameters reverbParams;

    // Pitch correction (simplified auto-tune simulation)
    float pitchCorrectionAmount = 0.5f;

    // Ad-lib state
    std::atomic<bool> adlibActive { false };
    int adlibSamplesRemaining = 0;
    static constexpr int adlibDurationSamples = 22050; // ~0.5 seconds at 44.1kHz

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginProcessor)
};

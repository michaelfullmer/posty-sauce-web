#include "PluginProcessor.h"
#include "PluginEditor.h"

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), true)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    addParameter(autoTuneAmt = new juce::AudioParameterFloat(
        juce::ParameterID("AUTOTUNE", 1), "Auto-Tune",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.5f));

    addParameter(reverbMix = new juce::AudioParameterFloat(
        juce::ParameterID("REVERB", 1), "Reverb",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f));

    addParameter(formant = new juce::AudioParameterFloat(
        juce::ParameterID("FORMANT", 1), "Formant",
        juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));

    addParameter(glideTime = new juce::AudioParameterFloat(
        juce::ParameterID("GLIDE", 1), "Glide",
        juce::NormalisableRange<float>(0.0f, 500.0f, 1.0f), 50.0f));
}

PluginProcessor::~PluginProcessor()
{
}

const juce::String PluginProcessor::getName() const
{
    return JucePlugin_Name;
}

bool PluginProcessor::acceptsMidi() const
{
    return false;
}

bool PluginProcessor::producesMidi() const
{
    return false;
}

bool PluginProcessor::isMidiEffect() const
{
    return false;
}

double PluginProcessor::getTailLengthSeconds() const
{
    return 2.0;
}

int PluginProcessor::getNumPrograms()
{
    return 1;
}

int PluginProcessor::getCurrentProgram()
{
    return 0;
}

void PluginProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String PluginProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void PluginProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void PluginProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    reverb.prepare(spec);

    reverbParams.roomSize = 0.6f;
    reverbParams.damping = 0.4f;
    reverbParams.wetLevel = 0.3f;
    reverbParams.dryLevel = 0.7f;
    reverbParams.width = 1.0f;
    reverbParams.freezeMode = 0.0f;
    reverb.setParameters(reverbParams);

    smoothedFormant = formant->get();
    smoothedAutoTune = autoTuneAmt->get();
}

void PluginProcessor::releaseResources()
{
    reverb.reset();
}

bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    float targetAutoTune = autoTuneAmt->get();
    float reverbAmount = reverbMix->get();
    float targetFormant = formant->get();
    float glideMs = glideTime->get();

    float glideCoeff = 1.0f;
    if (glideMs > 0.0f)
    {
        float glideSamples = static_cast<float>(currentSampleRate) * glideMs / 1000.0f;
        glideCoeff = 1.0f - std::exp(-1.0f / glideSamples);
    }

    reverbParams.wetLevel = reverbAmount;
    reverbParams.dryLevel = 1.0f - reverbAmount * 0.5f;
    reverb.setParameters(reverbParams);

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer(channel);
        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            smoothedFormant += glideCoeff * (targetFormant - smoothedFormant);
            smoothedAutoTune += glideCoeff * (targetAutoTune - smoothedAutoTune);

            float input = channelData[sample];

            if (smoothedAutoTune > 0.001f || std::abs(smoothedFormant) > 0.001f)
            {
                float formantFactor = 1.0f + smoothedFormant * 0.02f;
                float saturated = std::tanh(input * formantFactor * (1.0f + smoothedAutoTune * 0.5f));
                channelData[sample] = juce::jlimit(-1.0f, 1.0f,
                    input * (1.0f - smoothedAutoTune * 0.3f) + saturated * smoothedAutoTune * 0.3f);
            }
        }
    }

    if (rockstarSamplesRemaining > 0)
    {
        rockstarSamplesRemaining -= buffer.getNumSamples();
        if (rockstarSamplesRemaining <= 0)
            rockstarModeActive.store(false);

        if (random.nextFloat() < 0.08f)
            triggerAdlib();
    }

    if (travisSamplesRemaining > 0)
    {
        travisSamplesRemaining -= buffer.getNumSamples();
        if (travisSamplesRemaining <= 0)
            travisModeActive.store(false);

        if (random.nextFloat() < 0.15f)
            triggerAdlib();
    }

    if (adlibSamplesRemaining > 0)
    {
        int samplesToProcess = std::min(adlibSamplesRemaining, buffer.getNumSamples());

        for (int channel = 0; channel < totalNumInputChannels; ++channel)
        {
            auto* channelData = buffer.getWritePointer(channel);
            for (int sample = 0; sample < samplesToProcess; ++sample)
            {
                channelData[sample] = std::tanh(channelData[sample] * 1.5f);
            }
        }

        adlibSamplesRemaining -= samplesToProcess;
        if (adlibSamplesRemaining <= 0)
            adlibActive.store(false);
    }

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    reverb.process(context);
}

bool PluginProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* PluginProcessor::createEditor()
{
    return new PluginEditor(*this);
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    stream.writeFloat(autoTuneAmt->get());
    stream.writeFloat(reverbMix->get());
    stream.writeFloat(formant->get());
    stream.writeFloat(glideTime->get());
}

void PluginProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    *autoTuneAmt = stream.readFloat();
    *reverbMix = stream.readFloat();
    *formant = stream.readFloat();
    *glideTime = stream.readFloat();
}

void PluginProcessor::triggerAdlib()
{
    adlibActive.store(true);
    adlibSamplesRemaining = adlibDurationSamples;
}

void PluginProcessor::activateRockstarMode()
{
    *autoTuneAmt = 1.0f;
    *formant = 4.0f;
    *glideTime = 120.0f;
    *reverbMix = 0.45f;

    rockstarModeActive.store(true);
    rockstarSamplesRemaining = static_cast<int>(currentSampleRate * 8.0);
}

void PluginProcessor::activateTravisMode()
{
    *autoTuneAmt = 1.0f;
    *formant = -5.5f;
    *glideTime = 220.0f;
    *reverbMix = 0.7f;

    travisModeActive.store(true);
    travisSamplesRemaining = static_cast<int>(currentSampleRate * 12.0);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PluginProcessor();
}

#include "PluginProcessor.h"
#include "PluginEditor.h"

PluginProcessor::PluginProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)) {
}

PluginProcessor::~PluginProcessor() {
}

void PluginProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    eqProcessor.prepare(sampleRate, samplesPerBlock);
}

void PluginProcessor::releaseResources() {
}

bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet()
        && (layouts.getMainInputChannelSet() == juce::AudioChannelSet::mono()
            || layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo());
}

void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    
    auto numChannels = buffer.getNumChannels();
    auto numSamples = buffer.getNumSamples();
    
    if (numChannels >= 2) {
        auto* leftChannel = buffer.getWritePointer(0);
        auto* rightChannel = buffer.getWritePointer(1);
        eqProcessor.processBlock(leftChannel, rightChannel, numSamples);
    }
}

void PluginProcessor::processBlockBypassed(juce::AudioBuffer<float>&, juce::MidiBuffer&) {
}

juce::AudioProcessorEditor* PluginProcessor::createEditor() {
    return new PluginEditor(*this);
}

const juce::String PluginProcessor::getName() const {
    return JucePlugin_Name;
}

void PluginProcessor::getStateInformation(juce::MemoryBlock& destData) {
    // TODO: Save plugin state
}

void PluginProcessor::setStateInformation(const void* data, int sizeInBytes) {
    // TODO: Load plugin state
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new PluginProcessor();
}

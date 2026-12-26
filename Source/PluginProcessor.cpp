#include "PluginProcessor.h"
#include "PluginEditor.h"

AmpknobA2AudioProcessor::AmpknobA2AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)) {}

void AmpknobA2AudioProcessor::prepareToPlay(double, int) {}
void AmpknobA2AudioProcessor::releaseResources() {}

void AmpknobA2AudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    for (int channel = getTotalNumInputChannels();
         channel < getTotalNumOutputChannels(); ++channel)
        buffer.clear(channel, 0, buffer.getNumSamples());
}

juce::AudioProcessorEditor* AmpknobA2AudioProcessor::createEditor() {
    return new AmpknobA2AudioProcessorEditor(*this);
}
bool AmpknobA2AudioProcessor::hasEditor() const { return true; }
const juce::String AmpknobA2AudioProcessor::getName() const { return "AmpknobA2"; }
bool AmpknobA2AudioProcessor::acceptsMidi() const { return false; }
bool AmpknobA2AudioProcessor::producesMidi() const { return false; }
bool AmpknobA2AudioProcessor::isMidiEffect() const { return false; }
double AmpknobA2AudioProcessor::getTailLengthSeconds() const { return 0.0; }
int AmpknobA2AudioProcessor::getNumPrograms() { return 1; }
int AmpknobA2AudioProcessor::getCurrentProgram() { return 0; }
void AmpknobA2AudioProcessor::setCurrentProgram(int) {}
const juce::String AmpknobA2AudioProcessor::getProgramName(int) { return {}; }
void AmpknobA2AudioProcessor::changeProgramName(int, const juce::String&) {}
void AmpknobA2AudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void AmpknobA2AudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new AmpknobA2AudioProcessor();
}

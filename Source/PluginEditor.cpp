#include "PluginEditor.h"

AmpknobA2AudioProcessorEditor::AmpknobA2AudioProcessorEditor(
    AmpknobA2AudioProcessor& processor)
    : AudioProcessorEditor(&processor) {
    titleLabel.setText("AMKNOB A2", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centred);
    titleLabel.setFont(juce::Font(30.0f, juce::Font::bold));
    addAndMakeVisible(titleLabel);
    setSize(700, 420);
}

void AmpknobA2AudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff17191e));
    g.setColour(juce::Colour(0xffd69b45));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 12.0f, 2.0f);
}

void AmpknobA2AudioProcessorEditor::resized() {
    titleLabel.setBounds(20, 25, getWidth() - 40, 60);
}

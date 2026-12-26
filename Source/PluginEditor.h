#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class AmpknobA2AudioProcessorEditor : public juce::AudioProcessorEditor {
public:
    explicit AmpknobA2AudioProcessorEditor(AmpknobA2AudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    juce::Label titleLabel;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AmpknobA2AudioProcessorEditor)
};

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "GUI/MainComponent.h"

class PluginEditor : public juce::AudioProcessorEditor {
public:
    explicit PluginEditor(juce::AudioProcessor& processor);
    ~PluginEditor() override;
    
    void paint(juce::Graphics&) override;
    void resized() override;
    
private:
    std::unique_ptr<AuroraEQ::GUI::MainComponent> mainComponent;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};

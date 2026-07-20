#include "PluginEditor.h"
#include "PluginProcessor.h"

PluginEditor::PluginEditor(juce::AudioProcessor& processor)
    : AudioProcessorEditor(processor) {
    
    setSize(1200, 400);
    
    mainComponent = std::make_unique<AuroraEQ::GUI::MainComponent>(
        static_cast<PluginProcessor&>(processor).getEQProcessor()
    );
    addAndMakeVisible(*mainComponent);
}

PluginEditor::~PluginEditor() {
}

void PluginEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xFF1E1E2E));
}

void PluginEditor::resized() {
    mainComponent->setBounds(getLocalBounds());
}

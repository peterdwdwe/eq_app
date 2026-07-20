#include "MainComponent.h"

namespace AuroraEQ::GUI {

    // ============ EQBandUI Implementation ============

    EQBandUI::EQBandUI(DSP::EQProcessor& processor, int index)
        : eqProcessor(processor), bandIndex(index) {
        
        // Create band label
        bandLabel = std::make_unique<juce::Label>();
        setupLabel(*bandLabel, juce::String(Constants::DEFAULT_FREQUENCIES[bandIndex], 0) + " Hz");
        addAndMakeVisible(*bandLabel);
        
        // Create gain slider
        gainSlider = std::make_unique<juce::Slider>(juce::Slider::LinearVertical, juce::Slider::TextBoxBelow);
        setupSlider(*gainSlider, Constants::MIN_GAIN, Constants::MAX_GAIN, 0.0f);
        gainSlider->setValue(0.0f);
        gainSlider->onValueChange = [this]() {
            eqProcessor.setBandGain(bandIndex, (float)gainSlider->getValue());
        };
        addAndMakeVisible(*gainSlider);
        
        // Create Q slider
        qSlider = std::make_unique<juce::Slider>(juce::Slider::RotaryVerticalDrag, juce::Slider::TextBoxBelow);
        setupSlider(*qSlider, Constants::MIN_Q, Constants::MAX_Q, 1.0f);
        qSlider->setValue(1.0f);
        qSlider->onValueChange = [this]() {
            eqProcessor.setBandQ(bandIndex, (float)qSlider->getValue());
        };
        addAndMakeVisible(*qSlider);
        
        // Create labels
        gainLabel = std::make_unique<juce::Label>("", "Gain (dB)");
        setupLabel(*gainLabel, "Gain");
        addAndMakeVisible(*gainLabel);
        
        qLabel = std::make_unique<juce::Label>("", "Q");
        setupLabel(*qLabel, "Q");
        addAndMakeVisible(*qLabel);
    }

    void EQBandUI::setupSlider(juce::Slider& slider, float minVal, float maxVal, float defaultVal) {
        slider.setRange(minVal, maxVal, 0.01f);
        slider.setValue(defaultVal);
        slider.setTextValueSuffix("");
        slider.setNumDecimalPlacesToDisplay(2);
    }

    void EQBandUI::setupLabel(juce::Label& label, const juce::String& text) {
        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setFont(juce::Font(12.0f, juce::Font::bold));
    }

    void EQBandUI::paint(juce::Graphics& g) {
        g.fillAll(juce::Colour(0xFF2D2D44));
        g.setColour(juce::Colour(0xFF1E1E2E));
        g.drawRect(getLocalBounds(), 1);
    }

    void EQBandUI::resized() {
        auto area = getLocalBounds().reduced(5);
        auto bandLabelHeight = 20;
        auto sliderAreaHeight = (area.getHeight() - bandLabelHeight - 60) / 2;

        bandLabel->setBounds(area.removeFromTop(bandLabelHeight));
        gainLabel->setBounds(area.removeFromTop(20));
        gainSlider->setBounds(area.removeFromTop(sliderAreaHeight));
        qLabel->setBounds(area.removeFromTop(20));
        qSlider->setBounds(area.removeFromTop(sliderAreaHeight));
    }

    // ============ MainComponent Implementation ============

    MainComponent::MainComponent(DSP::EQProcessor& processor)
        : eqProcessor(processor) {
        
        setLookAndFeel(&lookAndFeel);
        
        // Create title label
        titleLabel = std::make_unique<juce::Label>("", "Aurora EQ");
        titleLabel->setFont(juce::Font(24.0f, juce::Font::bold));
        titleLabel->setJustificationType(juce::Justification::centred);
        titleLabel->setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
        addAndMakeVisible(*titleLabel);
        
        // Create master gain slider
        masterGainLabel = std::make_unique<juce::Label>("", "Master Gain");
        masterGainLabel->setFont(juce::Font(12.0f, juce::Font::bold));
        masterGainLabel->setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
        addAndMakeVisible(*masterGainLabel);
        
        masterGainSlider = std::make_unique<juce::Slider>(juce::Slider::LinearHorizontal, juce::Slider::TextBoxRight);
        masterGainSlider->setRange(Constants::MIN_GAIN, Constants::MAX_GAIN, 0.1f);
        masterGainSlider->setValue(0.0f);
        masterGainSlider->setTextValueSuffix(" dB");
        masterGainSlider->onValueChange = [this]() {
            eqProcessor.setMasterGain((float)masterGainSlider->getValue());
        };
        addAndMakeVisible(*masterGainSlider);
        
        // Create bypass button
        bypassButton = std::make_unique<juce::ToggleButton>("Bypass");
        bypassButton->setColour(juce::ToggleButton::textColourId, juce::Colour(0xFFFFFFFF));
        bypassButton->onClick = [this]() {
            eqProcessor.setBypass(bypassButton->getToggleState());
        };
        addAndMakeVisible(*bypassButton);
        
        // Create band components
        for (int i = 0; i < Constants::NUM_BANDS; ++i) {
            bandComponents[i] = std::make_unique<EQBandUI>(eqProcessor, i);
            addAndMakeVisible(*bandComponents[i]);
        }
    }

    MainComponent::~MainComponent() {
        setLookAndFeel(nullptr);
    }

    void MainComponent::paint(juce::Graphics& g) {
        g.fillAll(juce::Colour(0xFF1E1E2E));
    }

    void MainComponent::resized() {
        auto area = getLocalBounds().reduced(10);
        
        // Title
        titleLabel->setBounds(area.removeFromTop(40));
        
        // Master controls
        auto masterArea = area.removeFromTop(60);
        masterGainLabel->setBounds(masterArea.removeFromLeft(100));
        masterGainSlider->setBounds(masterArea.removeFromLeft(200));
        bypassButton->setBounds(masterArea.removeFromLeft(100));
        
        // EQ bands - horizontal layout
        auto bandsArea = area;
        auto bandWidth = bandsArea.getWidth() / Constants::NUM_BANDS;
        
        for (int i = 0; i < Constants::NUM_BANDS; ++i) {
            auto bandArea = bandsArea.removeFromLeft(bandWidth);
            bandComponents[i]->setBounds(bandArea.reduced(5));
        }
    }

} // namespace AuroraEQ::GUI

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "../DSP/EQProcessor.h"
#include "../Core/Constants.h"
#include "LookAndFeel.h"
#include <array>

namespace AuroraEQ::GUI {

    class EQBandUI : public juce::Component {
    public:
        EQBandUI(DSP::EQProcessor& processor, int bandIndex);
        
        void paint(juce::Graphics& g) override;
        void resized() override;
        
        int getBandIndex() const { return bandIndex; }
        
    private:
        DSP::EQProcessor& eqProcessor;
        int bandIndex;
        
        std::unique_ptr<juce::Slider> gainSlider;
        std::unique_ptr<juce::Slider> qSlider;
        std::unique_ptr<juce::Label> bandLabel;
        std::unique_ptr<juce::Label> gainLabel;
        std::unique_ptr<juce::Label> qLabel;
        
        void setupSlider(juce::Slider& slider, float minVal, float maxVal, float defaultVal);
        void setupLabel(juce::Label& label, const juce::String& text);
    };

    class MainComponent : public juce::Component {
    public:
        MainComponent(DSP::EQProcessor& processor);
        ~MainComponent() override;
        
        void paint(juce::Graphics& g) override;
        void resized() override;
        
    private:
        DSP::EQProcessor& eqProcessor;
        
        std::unique_ptr<juce::Slider> masterGainSlider;
        std::unique_ptr<juce::ToggleButton> bypassButton;
        std::unique_ptr<juce::Label> titleLabel;
        std::unique_ptr<juce::Label> masterGainLabel;
        
        std::array<std::unique_ptr<EQBandUI>, Constants::NUM_BANDS> bandComponents;
        
        AuroraLookAndFeel lookAndFeel;
        
        void setupMasterControls();
        void setupBandComponents();
    };

} // namespace AuroraEQ::GUI

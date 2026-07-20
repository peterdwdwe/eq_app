#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace AuroraEQ::GUI {

    class AuroraLookAndFeel : public juce::LookAndFeel_V4 {
    public:
        AuroraLookAndFeel();
        
        void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                            float sliderPosProportional, float rotaryStartAngle,
                            float rotaryEndAngle, juce::Slider& slider) override;
        
        void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                             float sliderPos, float minSliderPos, float maxSliderPos,
                             const juce::Slider::SliderStyle style,
                             juce::Slider& slider) override;
        
    private:
        juce::Colour primaryColour;
        juce::Colour accentColour;
        juce::Colour backgroundColour;
        juce::Colour textColour;
    };

} // namespace AuroraEQ::GUI

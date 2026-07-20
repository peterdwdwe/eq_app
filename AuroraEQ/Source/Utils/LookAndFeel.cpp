#include "LookAndFeel.h"
#include <cmath>

namespace AuroraEQ::GUI {

    AuroraLookAndFeel::AuroraLookAndFeel()
        : primaryColour(0xFF1E1E2E),
          accentColour(0xFF6C5CE7),
          backgroundColour(0xFF2D2D44),
          textColour(0xFFFFFFFF) {
        
        setColour(juce::Slider::rotarySliderFillColourId, accentColour);
        setColour(juce::Slider::rotarySliderOutlineColourId, backgroundColour);
        setColour(juce::Slider::textBoxOutlineColourId, backgroundColour);
        setColour(juce::Slider::textBoxBackgroundColourId, primaryColour);
        setColour(juce::Slider::textBoxTextColourId, textColour);
        setColour(juce::Slider::thumbColourId, accentColour);
    }

    void AuroraLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPosProportional, float rotaryStartAngle,
                                            float rotaryEndAngle, juce::Slider& slider) {
        auto radius = (float)juce::jmin(width / 2, height / 2) - 2.0f;
        auto centreX = (float)x + (float)width * 0.5f;
        auto centreY = (float)y + (float)height * 0.5f;
        auto rx = centreX - radius;
        auto ry = centreY - radius;
        auto rw = radius * 2.0f;
        auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        // Draw background circle
        g.setColour(backgroundColour);
        g.fillEllipse(rx, ry, rw, rw);

        // Draw outline
        g.setColour(accentColour.withAlpha(0.5f));
        g.drawEllipse(rx, ry, rw, rw, 2.0f);

        // Draw progress arc
        juce::Path path;
        path.addCentredArc(centreX, centreY, radius, radius, 0.0f,
                          rotaryStartAngle, angle, true);
        g.setColour(accentColour);
        g.strokePath(path, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Draw slider thumb
        juce::Path thumb;
        auto thumbWidth = radius * 0.5f;
        thumb.addRectangle(-thumbWidth / 2, -radius * 0.8f, thumbWidth, radius * 0.3f);
        g.setColour(accentColour);
        g.fillPath(thumb, juce::AffineTransform::rotation(angle, centreX, centreY)
                         .translated(centreX, centreY));
    }

    void AuroraLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                            float sliderPos, float minSliderPos, float maxSliderPos,
                                            const juce::Slider::SliderStyle style,
                                            juce::Slider& slider) {
        // Draw background track
        g.setColour(backgroundColour);
        if (style == juce::Slider::SliderStyle::LinearHorizontal) {
            auto trackRect = juce::Rectangle<int>(x, y + height / 2 - 2, width, 4);
            g.fillRect(trackRect);

            // Draw filled portion
            g.setColour(accentColour);
            auto fillWidth = sliderPos - x;
            g.fillRect(juce::Rectangle<float>(x, y + height / 2 - 2, fillWidth, 4));
        }

        // Draw thumb
        auto thumbWidth = 12;
        auto thumbX = (int)sliderPos - thumbWidth / 2;
        auto thumbY = y + height / 2 - 6;
        g.setColour(accentColour);
        g.fillRect(thumbX, thumbY, thumbWidth, 12);
    }

} // namespace AuroraEQ::GUI

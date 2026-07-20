#pragma once

#include "../Core/Constants.h"
#include <array>
#include <cmath>

namespace AuroraEQ::DSP {

    // Biquad filter coefficients and state
    class BiquadFilter {
    public:
        BiquadFilter();
        
        void reset();
        void setCoefficients(float b0, float b1, float b2, float a1, float a2);
        void updatePeakCoefficients(float frequency, float gain, float Q, float sampleRate);
        void updateLowShelfCoefficients(float frequency, float gain, float Q, float sampleRate);
        void updateHighShelfCoefficients(float frequency, float gain, float Q, float sampleRate);
        
        float processSample(float sample);
        void processBlock(float* buffer, int numSamples);
        
    private:
        // Coefficients
        float b0, b1, b2, a1, a2;
        
        // State variables
        float x1, x2, y1, y2;
        
        float processMath(float sample);
    };

    // Individual EQ band
    class EQBand {
    public:
        EQBand();
        
        void setFrequency(float freq) { frequency = freq; }
        void setGain(float g) { gain = g; }
        void setQ(float q) { Q = q; }
        
        float getFrequency() const { return frequency; }
        float getGain() const { return gain; }
        float getQ() const { return Q; }
        
        void updateCoefficients(float sampleRate);
        float processSample(float sample);
        void reset();
        
    private:
        float frequency;
        float gain;
        float Q;
        BiquadFilter filter;
    };

    // Master EQ Processor
    class EQProcessor {
    public:
        EQProcessor();
        
        void prepare(double sampleRate, int samplesPerBlock);
        void reset();
        
        void setBandFrequency(int bandIndex, float frequency);
        void setBandGain(int bandIndex, float gain);
        void setBandQ(int bandIndex, float Q);
        
        float getBandFrequency(int bandIndex) const;
        float getBandGain(int bandIndex) const;
        float getBandQ(int bandIndex) const;
        
        void setMasterGain(float gain) { masterGain = gain; }
        float getMasterGain() const { return masterGain; }
        
        void setBypass(bool shouldBypass) { isBypassed = shouldBypass; }
        bool getBypass() const { return isBypassed; }
        
        void processBlock(float* leftChannel, float* rightChannel, int numSamples);
        
    private:
        std::array<EQBand, Constants::NUM_BANDS> bands;
        float masterGain;
        bool isBypassed;
        double currentSampleRate;
        
        void updateAllBandCoefficients();
    };

} // namespace AuroraEQ::DSP

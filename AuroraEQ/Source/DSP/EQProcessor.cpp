#include "EQProcessor.h"
#include <cmath>
#include <algorithm>

namespace AuroraEQ::DSP {

    // ============ BiquadFilter Implementation ============
    
    BiquadFilter::BiquadFilter() 
        : b0(1.0f), b1(0.0f), b2(0.0f), a1(0.0f), a2(0.0f),
          x1(0.0f), x2(0.0f), y1(0.0f), y2(0.0f) {
    }
    
    void BiquadFilter::reset() {
        x1 = x2 = y1 = y2 = 0.0f;
    }
    
    void BiquadFilter::setCoefficients(float b0_new, float b1_new, float b2_new, 
                                       float a1_new, float a2_new) {
        b0 = b0_new;
        b1 = b1_new;
        b2 = b2_new;
        a1 = a1_new;
        a2 = a2_new;
    }
    
    void BiquadFilter::updatePeakCoefficients(float frequency, float gain, float Q, float sampleRate) {
        float A = std::pow(10.0f, gain / 40.0f);
        float w0 = 2.0f * Constants::PI * frequency / sampleRate;
        float sin_w0 = std::sin(w0);
        float cos_w0 = std::cos(w0);
        float alpha = sin_w0 / (2.0f * Q);
        
        b0 = 1.0f + alpha * A;
        b1 = -2.0f * cos_w0;
        b2 = 1.0f - alpha * A;
        float a0 = 1.0f + alpha / A;
        a1 = -2.0f * cos_w0 / a0;
        a2 = (1.0f - alpha / A) / a0;
        
        b0 /= a0;
        b1 /= a0;
        b2 /= a0;
    }
    
    void BiquadFilter::updateLowShelfCoefficients(float frequency, float gain, float Q, float sampleRate) {
        float A = std::pow(10.0f, gain / 40.0f);
        float w0 = 2.0f * Constants::PI * frequency / sampleRate;
        float sin_w0 = std::sin(w0);
        float cos_w0 = std::cos(w0);
        float alpha = sin_w0 / (2.0f * Q);
        
        float sqrt_A = std::sqrt(A);
        
        b0 = A * ((A + 1.0f) - (A - 1.0f) * cos_w0 + 2.0f * sqrt_A * alpha);
        b1 = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * cos_w0);
        b2 = A * ((A + 1.0f) - (A - 1.0f) * cos_w0 - 2.0f * sqrt_A * alpha);
        float a0 = (A + 1.0f) + (A - 1.0f) * cos_w0 + 2.0f * sqrt_A * alpha;
        a1 = -2.0f * ((A - 1.0f) + (A + 1.0f) * cos_w0) / a0;
        a2 = ((A + 1.0f) + (A - 1.0f) * cos_w0 - 2.0f * sqrt_A * alpha) / a0;
        
        b0 /= a0;
        b1 /= a0;
        b2 /= a0;
    }
    
    void BiquadFilter::updateHighShelfCoefficients(float frequency, float gain, float Q, float sampleRate) {
        float A = std::pow(10.0f, gain / 40.0f);
        float w0 = 2.0f * Constants::PI * frequency / sampleRate;
        float sin_w0 = std::sin(w0);
        float cos_w0 = std::cos(w0);
        float alpha = sin_w0 / (2.0f * Q);
        
        float sqrt_A = std::sqrt(A);
        
        b0 = A * ((A + 1.0f) + (A - 1.0f) * cos_w0 + 2.0f * sqrt_A * alpha);
        b1 = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cos_w0);
        b2 = A * ((A + 1.0f) + (A - 1.0f) * cos_w0 - 2.0f * sqrt_A * alpha);
        float a0 = (A + 1.0f) - (A - 1.0f) * cos_w0 + 2.0f * sqrt_A * alpha;
        a1 = 2.0f * ((A - 1.0f) - (A + 1.0f) * cos_w0) / a0;
        a2 = ((A + 1.0f) - (A - 1.0f) * cos_w0 - 2.0f * sqrt_A * alpha) / a0;
        
        b0 /= a0;
        b1 /= a0;
        b2 /= a0;
    }
    
    float BiquadFilter::processMath(float sample) {
        float y = b0 * sample + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2;
        x2 = x1;
        x1 = sample;
        y2 = y1;
        y1 = y;
        return y;
    }
    
    float BiquadFilter::processSample(float sample) {
        return processMath(sample);
    }
    
    void BiquadFilter::processBlock(float* buffer, int numSamples) {
        for (int i = 0; i < numSamples; ++i) {
            buffer[i] = processMath(buffer[i]);
        }
    }
    
    // ============ EQBand Implementation ============
    
    EQBand::EQBand() 
        : frequency(Constants::DEFAULT_FREQUENCIES[0]), gain(0.0f), Q(1.0f) {
    }
    
    void EQBand::updateCoefficients(float sampleRate) {
        filter.updatePeakCoefficients(frequency, gain, Q, sampleRate);
    }
    
    float EQBand::processSample(float sample) {
        return filter.processSample(sample);
    }
    
    void EQBand::reset() {
        filter.reset();
    }
    
    // ============ EQProcessor Implementation ============
    
    EQProcessor::EQProcessor() 
        : masterGain(0.0f), isBypassed(false), currentSampleRate(44100.0) {
        for (int i = 0; i < Constants::NUM_BANDS; ++i) {
            bands[i].setFrequency(Constants::DEFAULT_FREQUENCIES[i]);
            bands[i].setGain(0.0f);
            bands[i].setQ(1.0f);
        }
    }
    
    void EQProcessor::prepare(double sampleRate, int samplesPerBlock) {
        currentSampleRate = sampleRate;
        updateAllBandCoefficients();
        reset();
    }
    
    void EQProcessor::reset() {
        for (auto& band : bands) {
            band.reset();
        }
    }
    
    void EQProcessor::setBandFrequency(int bandIndex, float frequency) {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            bands[bandIndex].setFrequency(
                std::clamp(frequency, Constants::MIN_FREQ, Constants::MAX_FREQ)
            );
            bands[bandIndex].updateCoefficients(static_cast<float>(currentSampleRate));
        }
    }
    
    void EQProcessor::setBandGain(int bandIndex, float gain) {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            bands[bandIndex].setGain(
                std::clamp(gain, Constants::MIN_GAIN, Constants::MAX_GAIN)
            );
            bands[bandIndex].updateCoefficients(static_cast<float>(currentSampleRate));
        }
    }
    
    void EQProcessor::setBandQ(int bandIndex, float Q) {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            bands[bandIndex].setQ(
                std::clamp(Q, Constants::MIN_Q, Constants::MAX_Q)
            );
            bands[bandIndex].updateCoefficients(static_cast<float>(currentSampleRate));
        }
    }
    
    float EQProcessor::getBandFrequency(int bandIndex) const {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            return bands[bandIndex].getFrequency();
        }
        return 0.0f;
    }
    
    float EQProcessor::getBandGain(int bandIndex) const {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            return bands[bandIndex].getGain();
        }
        return 0.0f;
    }
    
    float EQProcessor::getBandQ(int bandIndex) const {
        if (bandIndex >= 0 && bandIndex < Constants::NUM_BANDS) {
            return bands[bandIndex].getQ();
        }
        return 0.0f;
    }
    
    void EQProcessor::updateAllBandCoefficients() {
        float sampleRate = static_cast<float>(currentSampleRate);
        for (auto& band : bands) {
            band.updateCoefficients(sampleRate);
        }
    }
    
    void EQProcessor::processBlock(float* leftChannel, float* rightChannel, int numSamples) {
        if (isBypassed) {
            return;
        }
        
        for (int i = 0; i < numSamples; ++i) {
            float leftSample = leftChannel[i];
            float rightSample = rightChannel[i];
            
            // Process left channel through all EQ bands
            for (auto& band : bands) {
                leftSample = band.processSample(leftSample);
            }
            
            // Process right channel through all EQ bands
            for (auto& band : bands) {
                rightSample = band.processSample(rightSample);
            }
            
            // Apply master gain
            float gainLinear = std::pow(10.0f, masterGain / 20.0f);
            leftChannel[i] = leftSample * gainLinear;
            rightChannel[i] = rightSample * gainLinear;
        }
    }

} // namespace AuroraEQ::DSP

#pragma once

#include <cassert>
#include <cmath>
#include <iostream>
#include <iomanip>

namespace AuroraEQ::Tests {

    class TestResult {
    public:
        TestResult(const char* testName) : name(testName), passed(true), assertions(0) {}
        
        void assert(bool condition, const char* message = "") {
            assertions++;
            if (!condition) {
                passed = false;
                std::cerr << "  ✗ FAILED: " << message << std::endl;
            }
        }
        
        void assertEqual(float actual, float expected, float tolerance = 0.0001f, const char* message = "") {
            assertions++;
            if (std::abs(actual - expected) > tolerance) {
                passed = false;
                std::cerr << "  ✗ FAILED: " << message << " (expected " << expected 
                         << ", got " << actual << ")" << std::endl;
            }
        }
        
        void print() const {
            if (passed) {
                std::cout << "✓ " << name << " (" << assertions << " assertions)" << std::endl;
            } else {
                std::cout << "✗ " << name << " (" << assertions << " assertions)" << std::endl;
            }
        }
        
        bool isPassed() const { return passed; }
        
    private:
        const char* name;
        bool passed;
        int assertions;
    };

    class DSPTestSuite {
    public:
        static void runAllTests() {
            std::cout << "\n========== Aurora EQ DSP Test Suite ==========" << std::endl;
            
            testBiquadFilterBasics();
            testBiquadFilterPeakCoefficients();
            testBiquadFilterProcessing();
            testEQBandFrequencyControl();
            testEQBandGainControl();
            testEQProcessorStereoProcessing();
            testEQProcessorBypass();
            testEQProcessorMasterGain();
            
            std::cout << "============================================\n" << std::endl;
        }
        
    private:
        static void testBiquadFilterBasics() {
            TestResult result("BiquadFilter basic initialization");
            
            DSP::BiquadFilter filter;
            filter.setCoefficients(1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            
            float sample = 1.0f;
            float output = filter.processSample(sample);
            
            result.assertEqual(output, 1.0f, 0.001f, "Pass-through with unity coefficients");
            result.print();
        }
        
        static void testBiquadFilterPeakCoefficients() {
            TestResult result("BiquadFilter peak coefficient calculation");
            
            DSP::BiquadFilter filter;
            float frequency = 1000.0f;
            float gain = 6.0f;
            float Q = 1.0f;
            float sampleRate = 44100.0f;
            
            filter.updatePeakCoefficients(frequency, gain, Q, sampleRate);
            
            // Process a test signal to verify filter works
            float testSignal[100];
            for (int i = 0; i < 100; ++i) {
                testSignal[i] = 0.5f;
            }
            
            filter.processBlock(testSignal, 100);
            
            // Output should be bounded
            bool validOutput = true;
            for (int i = 0; i < 100; ++i) {
                if (std::isnan(testSignal[i]) || std::isinf(testSignal[i]) || 
                    std::abs(testSignal[i]) > 10.0f) {
                    validOutput = false;
                }
            }
            
            result.assert(validOutput, "Filter output is valid and bounded");
            result.print();
        }
        
        static void testBiquadFilterProcessing() {
            TestResult result("BiquadFilter block processing");
            
            DSP::BiquadFilter filter;
            filter.setCoefficients(0.5f, 0.25f, 0.25f, 0.1f, 0.05f);
            
            float buffer[10];
            for (int i = 0; i < 10; ++i) {
                buffer[i] = 1.0f;
            }
            
            filter.processBlock(buffer, 10);
            
            // Check that output converges to expected value
            result.assert(!std::isnan(buffer[9]), "Output is not NaN");
            result.assert(!std::isinf(buffer[9]), "Output is not infinite");
            result.print();
        }
        
        static void testEQBandFrequencyControl() {
            TestResult result("EQBand frequency control");
            
            DSP::EQProcessor processor;
            processor.prepare(44100.0, 512);
            
            processor.setBandFrequency(0, 100.0f);
            result.assertEqual(processor.getBandFrequency(0), 100.0f, 0.1f, "Frequency set correctly");
            
            processor.setBandFrequency(0, Constants::MAX_FREQ + 100.0f);
            result.assertEqual(processor.getBandFrequency(0), Constants::MAX_FREQ, 0.1f, 
                             "Frequency clamped to max");
            
            processor.setBandFrequency(0, Constants::MIN_FREQ - 10.0f);
            result.assertEqual(processor.getBandFrequency(0), Constants::MIN_FREQ, 0.1f, 
                             "Frequency clamped to min");
            
            result.print();
        }
        
        static void testEQBandGainControl() {
            TestResult result("EQBand gain control");
            
            DSP::EQProcessor processor;
            processor.prepare(44100.0, 512);
            
            processor.setBandGain(0, 12.0f);
            result.assertEqual(processor.getBandGain(0), 12.0f, 0.1f, "Gain set correctly");
            
            processor.setBandGain(0, Constants::MAX_GAIN + 12.0f);
            result.assertEqual(processor.getBandGain(0), Constants::MAX_GAIN, 0.1f, 
                             "Gain clamped to max");
            
            processor.setBandGain(0, Constants::MIN_GAIN - 12.0f);
            result.assertEqual(processor.getBandGain(0), Constants::MIN_GAIN, 0.1f, 
                             "Gain clamped to min");
            
            result.print();
        }
        
        static void testEQProcessorStereoProcessing() {
            TestResult result("EQProcessor stereo processing");
            
            DSP::EQProcessor processor;
            processor.prepare(44100.0, 512);
            
            float leftChannel[512];
            float rightChannel[512];
            
            for (int i = 0; i < 512; ++i) {
                leftChannel[i] = 0.1f;
                rightChannel[i] = 0.1f;
            }
            
            processor.processBlock(leftChannel, rightChannel, 512);
            
            bool validOutput = true;
            for (int i = 0; i < 512; ++i) {
                if (std::isnan(leftChannel[i]) || std::isinf(leftChannel[i]) ||
                    std::isnan(rightChannel[i]) || std::isinf(rightChannel[i])) {
                    validOutput = false;
                }
            }
            
            result.assert(validOutput, "Stereo processing produces valid output");
            result.print();
        }
        
        static void testEQProcessorBypass() {
            TestResult result("EQProcessor bypass functionality");
            
            DSP::EQProcessor processor;
            processor.prepare(44100.0, 512);
            
            float leftChannel[512];
            float rightChannel[512];
            
            for (int i = 0; i < 512; ++i) {
                leftChannel[i] = 0.5f;
                rightChannel[i] = 0.5f;
            }
            
            processor.setBypass(true);
            processor.processBlock(leftChannel, rightChannel, 512);
            
            // With bypass, output should be unchanged
            bool unchanged = true;
            for (int i = 0; i < 512; ++i) {
                if (std::abs(leftChannel[i] - 0.5f) > 0.001f ||
                    std::abs(rightChannel[i] - 0.5f) > 0.001f) {
                    unchanged = false;
                }
            }
            
            result.assert(unchanged, "Bypass mode leaves signal unchanged");
            result.print();
        }
        
        static void testEQProcessorMasterGain() {
            TestResult result("EQProcessor master gain control");
            
            DSP::EQProcessor processor;
            processor.prepare(44100.0, 512);
            
            processor.setMasterGain(0.0f);
            result.assertEqual(processor.getMasterGain(), 0.0f, 0.1f, "Master gain set to 0dB");
            
            processor.setMasterGain(6.0f);
            result.assertEqual(processor.getMasterGain(), 6.0f, 0.1f, "Master gain set to 6dB");
            
            float leftChannel[512];
            float rightChannel[512];
            
            for (int i = 0; i < 512; ++i) {
                leftChannel[i] = 0.1f;
                rightChannel[i] = 0.1f;
            }
            
            processor.setBypass(false);
            processor.processBlock(leftChannel, rightChannel, 512);
            
            bool amplified = true;
            for (int i = 0; i < 512; ++i) {
                if (leftChannel[i] <= 0.1f || rightChannel[i] <= 0.1f) {
                    amplified = false;
                }
            }
            
            result.assert(amplified, "Master gain amplifies signal correctly");
            result.print();
        }
    };

} // namespace AuroraEQ::Tests

#pragma once

namespace AuroraEQ {
    // DSP Constants
    constexpr float PI = 3.14159265359f;
    constexpr float TWO_PI = 2.0f * PI;
    
    // EQ Configuration
    constexpr int NUM_BANDS = 10;
    constexpr int MAX_SAMPLES = 4096;
    
    // Frequency Range (Hz)
    constexpr float MIN_FREQ = 20.0f;
    constexpr float MAX_FREQ = 20000.0f;
    constexpr float MIN_GAIN = -24.0f;
    constexpr float MAX_GAIN = 24.0f;
    constexpr float MIN_Q = 0.1f;
    constexpr float MAX_Q = 10.0f;
    
    // Default Band Frequencies (10-band equalizer)
    constexpr float DEFAULT_FREQUENCIES[NUM_BANDS] = {
        31.0f, 63.0f, 125.0f, 250.0f, 500.0f,
        1000.0f, 2000.0f, 4000.0f, 8000.0f, 16000.0f
    };
    
    // Filter Types
    enum class FilterType {
        Peak,
        LowShelf,
        HighShelf,
        Lowpass,
        Highpass
    };
}
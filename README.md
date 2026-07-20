# Aurora EQ - VST Equalizer Plugin

A professional 10-band parametric equalizer VST3/AU plugin built with JUCE framework. Features modern UI, comprehensive DSP engine, and full plugin integration.

## Features

✨ **10-Band Parametric Equalizer**
- Standard center frequencies: 31Hz, 63Hz, 125Hz, 250Hz, 500Hz, 1kHz, 2kHz, 4kHz, 8kHz, 16kHz
- Gain range: -24dB to +24dB
- Q factor: 0.1 to 10.0
- Peak, low-shelf, and high-shelf filter types

🎨 **Modern User Interface**
- Dark theme with purple accents
- 10 vertical band sliders for gain control
- Rotary Q (resonance) controls per band
- Master gain slider
- Bypass toggle
- Responsive layout (1200x400 default)

🔧 **Professional Plugin Features**
- Stereo audio processing
- Real-time parameter control
- Bypass functionality
- JUCE framework integration
- VST3 and AU format support

🧪 **Comprehensive Testing**
- 8 unit test categories
- DSP algorithm validation
- Boundary condition testing
- Stereo processing verification
- Automated CI/CD pipeline

## Quick Start

### Prerequisites

- CMake 3.16+
- C++17 compatible compiler
- Git

### Building

```bash
# Clone the repository
git clone https://github.com/peterdwdwe/eq_app.git
cd eq_app

# Create build directory
mkdir build
cd build

# Configure CMake (JUCE will be automatically downloaded)
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the plugin
cmake --build . --config Release

# Run tests
ctest --output-on-failure
# or directly
./AuroraEQTests
```

### Build Generators

On different platforms, specify the generator:

**Windows (with Visual Studio):**
```bash
cmake .. -G "Visual Studio 17 2022" -A x64
```

**macOS:**
```bash
cmake .. -G "Xcode"
```

**Linux:**
```bash
cmake .. -G "Unix Makefiles"
```

**Cross-platform (Ninja):**
```bash
cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release
```

## Project Structure

```
eq_app/
├── AuroraEQ/
│   ├── CMakeLists.txt              # Plugin build configuration
│   └── Source/
│       ├── Core/
│       │   ├── Constants.h         # DSP constants and configuration
│       │   └── Version.h
│       ├── DSP/
│       │   ├── EQProcessor.h       # Core EQ engine
│       │   └── EQProcessor.cpp     # DSP implementation
│       ├── GUI/
│       │   ├── MainComponent.h     # Main GUI component
│       │   └── MainComponent.cpp   # GUI implementation
│       ├── Utils/
│       │   ├── LookAndFeel.h       # Custom theme
│       │   └── LookAndFeel.cpp
│       ├── PluginProcessor.h       # JUCE AudioProcessor
│       ├── PluginProccesssor.cpp   # Processor implementation
│       ├── PluginEditor.h          # Plugin window
│       └── PluginEditor.cpp
├── Tests/
│   ├── CMakeLists.txt              # Test build configuration
│   ├── DSPTests.h                  # Unit test suite
│   └── main.cpp                    # Test runner
├── CMakeLists.txt                  # Root build configuration
└── .github/
    └── workflows/
        └── build.yml               # CI/CD pipeline
```

## DSP Architecture

### BiquadFilter
- Industry-standard biquad implementation
- Coefficient calculation for peak, low-shelf, high-shelf filters
- Direct Form II topology
- State management for sample-by-sample processing

### EQBand
- Individual parametric EQ band wrapper
- Frequency, gain, Q control
- Automatic coefficient updating
- Reset/bypass support

### EQProcessor
- 10-band stereo equalizer engine
- Master gain control
- Bypass functionality
- Parameter validation and clamping

## GUI Components

### AuroraLookAndFeel
- Custom JUCE LookAndFeel implementation
- Rotary slider rendering for Q control
- Linear slider rendering for gain
- Dark theme (0xFF1E1E2E background, 0xFF6C5CE7 accents)

### EQBandUI
- Individual band component
- Gain slider (vertical)
- Q slider (rotary)
- Frequency label
- Real-time parameter updates

### MainComponent
- 10-band horizontal layout
- Master gain control
- Bypass button
- Title display

## Testing

The test suite covers:

1. **BiquadFilter Tests**
   - Initialization and coefficient setting
   - Peak coefficient calculations
   - Block processing validity

2. **EQBand Tests**
   - Frequency control with boundary clamping
   - Gain control with min/max validation
   - Q factor management

3. **EQProcessor Tests**
   - Stereo audio processing
   - Bypass mode functionality
   - Master gain amplification
   - Parameter boundary conditions

Run tests:
```bash
cd build
ctest --output-on-failure
```

## CI/CD Pipeline

GitHub Actions workflow automatically:
- Builds on Windows, macOS, and Linux
- Runs on every push and pull request
- Uploads build artifacts
- Validates DSP algorithms

## Plugin Parameters

| Parameter | Range | Default | Unit |
|-----------|-------|---------|------|
| Band Gain | -24 to +24 | 0 | dB |
| Band Q | 0.1 to 10.0 | 1.0 | - |
| Master Gain | -24 to +24 | 0 | dB |
| Bypass | Off/On | Off | - |

## Development

### Adding New Features

1. **New Filter Type:**
   - Add enum to `Constants.h`
   - Implement coefficient calculation in `BiquadFilter`
   - Add test case in `DSPTests.h`

2. **GUI Enhancement:**
   - Modify `MainComponent` or add new component
   - Update `AuroraLookAndFeel` for custom rendering
   - Resize handling in `resized()` method

3. **Parameter:**
   - Add to `EQProcessor` getter/setter
   - Update `PluginProcessor` parameter handling
   - Add UI control in `MainComponent`

### Code Style

- C++17 standard
- JUCE conventions
- Consistent indentation (4 spaces)
- Meaningful variable names
- Comments for complex algorithms

## Performance Notes

- **Real-time Safe:** DSP processing uses lock-free algorithms where possible
- **Latency:** Minimal - biquad filters add negligible latency
- **CPU:** Efficient direct form II implementation
- **Memory:** Fixed buffer allocation, no dynamic allocation in audio thread

## Known Limitations

- Preset system not yet implemented
- MIDI automation ready but not exposed
- Frequency response graph visualization not included
- State saving/loading to be implemented

## Roadmap

- [ ] Preset management system
- [ ] Plugin parameter automation support
- [ ] Frequency response analyzer
- [ ] Additional filter types (notch, bandpass)
- [ ] Undo/redo support
- [ ] A/B comparison
- [ ] Visual spectrum analyzer

## License

[Your license here]

## Contributing

Contributions welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Add tests for new functionality
4. Submit a pull request

## Support

For issues, feature requests, or questions, please create an issue on GitHub.

## Author

Aurora Audio Team

---

**Built with [JUCE Framework](https://juce.com/)** - The most powerful C++ framework for creating desktop and mobile apps.

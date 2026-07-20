# AuroraEQ VST Plugin CMakeLists.txt

juce_add_plugin(AuroraEQ
    PRODUCT_NAME "Aurora EQ"
    COMPANY_NAME "AuroraAudio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE AuEQ
    PLUGIN_CODE AuEQ
    FORMATS VST3 AU
    VST3_CATEGORIES "EQ"
    AU_MAIN_TYPE "kAudioUnitType_MIDIProcessor"
    COMPANY_WEBSITE "https://github.com/peterdwdwe/eq_app"
    COMPANY_EMAIL "support@auroraudio.dev"
    PLUGIN_NAME "Aurora EQ"
)

# Add source files
target_sources(AuroraEQ PRIVATE
    Source/PluginProcessor.h
    Source/PluginProccesssor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
    Source/DSP/EQProcessor.h
    Source/DSP/EQProcessor.cpp
    Source/GUI/MainComponent.h
    Source/GUI/MainComponent.cpp
    Source/Utils/LookAndFeel.h
    Source/Utils/LookAndFeel.cpp
    Source/Core/Constants.h
    Source/Core/Version.h
)

# Link JUCE modules
target_link_libraries(AuroraEQ PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_dsp
)

# Include directories
target_include_directories(AuroraEQ PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Core
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/DSP
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/GUI
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Utils
)

# Compiler-specific settings
if (MSVC)
    target_compile_options(AuroraEQ PRIVATE /W4 /WX)
else()
    target_compile_options(AuroraEQ PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Optimization settings
if (CMAKE_BUILD_TYPE MATCHES Release)
    if (MSVC)
        target_compile_options(AuroraEQ PRIVATE /O2)
    else()
        target_compile_options(AuroraEQ PRIVATE -O3)
    endif()
endif()

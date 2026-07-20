cmake_minimum_required(VERSION 3.16)

project(AuroraEQ VERSION 1.0.0 LANGUAGES CXX C)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable testing
enable_testing()

# Fetch JUCE from GitHub
include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.1.1
)
FetchContent_MakeAvailable(JUCE)

# Add the plugin subdirectory
add_subdirectory(AuroraEQ)

# Add tests subdirectory
add_subdirectory(Tests)



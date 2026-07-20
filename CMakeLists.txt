cmake_minimum_required(VERSION 3.16)

project(AuroraEQ VERSION 1.0.0 LANGUAGES CXX C)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# JUCE configuration
add_subdirectory(Modules/JUCE)

# Add the plugin subdirectory
add_subdirectory(AuroraEQ)

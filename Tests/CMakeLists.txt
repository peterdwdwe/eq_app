# Tests CMakeLists.txt

add_executable(AuroraEQTests
    main.cpp
    DSPTests.h
    ../AuroraEQ/Source/DSP/EQProcessor.h
    ../AuroraEQ/Source/DSP/EQProcessor.cpp
    ../AuroraEQ/Source/Core/Constants.h
)

target_include_directories(AuroraEQTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../AuroraEQ/Source
)

set_target_properties(AuroraEQTests PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

if (MSVC)
    target_compile_options(AuroraEQTests PRIVATE /W4)
else()
    target_compile_options(AuroraEQTests PRIVATE -Wall -Wextra)
endif()

add_test(NAME DSPTests COMMAND AuroraEQTests)

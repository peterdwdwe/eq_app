#include "DSPTests.h"
#include "../AuroraEQ/Source/DSP/EQProcessor.h"

int main() {
    try {
        AuroraEQ::Tests::DSPTestSuite::runAllTests();
        std::cout << "All tests completed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test error: " << e.what() << std::endl;
        return 1;
    }
}

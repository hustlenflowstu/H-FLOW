#include "../Source/Core/SampleAnalyzer.h"

#include <cmath>
#include <iostream>
#include <vector>

namespace
{
bool nearlyEqual(double a, double b, double tolerance = 1.0e-5)
{
    return std::abs(a - b) <= tolerance;
}
}

int main()
{
    using hflow::core::SampleAnalyzer;

    const auto empty = SampleAnalyzer::analyzeMono({}, 48000.0);
    if (empty.hasAudio || empty.durationSeconds != 0.0)
    {
        std::cerr << "Empty input test failed\n";
        return 1;
    }

    std::vector<float> constant(48000, 0.5f);
    const auto constantResult = SampleAnalyzer::analyzeMono(constant, 48000.0);
    if (!constantResult.hasAudio
        || !nearlyEqual(constantResult.durationSeconds, 1.0)
        || !nearlyEqual(constantResult.peak, 0.5)
        || !nearlyEqual(constantResult.rms, 0.5))
    {
        std::cerr << "Constant signal metrics test failed\n";
        return 1;
    }

    std::vector<float> silence(24000, 0.0f);
    const auto silenceResult = SampleAnalyzer::analyzeMono(silence, 48000.0);
    if (!nearlyEqual(silenceResult.rms, 0.0)
        || silenceResult.detectedTransients != 0)
    {
        std::cerr << "Silence test failed\n";
        return 1;
    }

    std::cout << "All H-FLOW core tests passed.\n";
    return 0;
}

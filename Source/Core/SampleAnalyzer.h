#pragma once

#include <cstddef>
#include <vector>

namespace hflow::core
{
struct SampleAnalysis
{
    double durationSeconds = 0.0;
    double peak = 0.0;
    double rms = 0.0;
    std::size_t detectedTransients = 0;
    bool hasAudio = false;
};

class SampleAnalyzer
{
public:
    // Analyzes an interleaved or mono analysis buffer. For stereo files, pass a
    // mono analysis copy (e.g. average L/R) so the original stereo source stays intact.
    static SampleAnalysis analyzeMono(const std::vector<float>& samples,
                                      double sampleRate,
                                      double transientThreshold = 0.035);
};
} // namespace hflow::core

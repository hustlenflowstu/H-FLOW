#include "SampleAnalyzer.h"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace hflow::core
{
SampleAnalysis SampleAnalyzer::analyzeMono(const std::vector<float>& samples,
                                           double sampleRate,
                                           double transientThreshold)
{
    SampleAnalysis result;

    if (samples.empty() || sampleRate <= 0.0)
        return result;

    result.hasAudio = true;
    result.durationSeconds = static_cast<double>(samples.size()) / sampleRate;

    double sumSquares = 0.0;
    for (const auto sample : samples)
    {
        const auto value = static_cast<double>(sample);
        result.peak = std::max(result.peak, std::abs(value));
        sumSquares += value * value;
    }

    result.rms = std::sqrt(sumSquares / static_cast<double>(samples.size()));

    // Simple first-pass transient detector:
    // compare short-window energy against the previous window. This is a
    // prototype heuristic, not a production onset detector.
    constexpr std::size_t windowMs = 10;
    const auto windowSize = std::max<std::size_t>(
        1, static_cast<std::size_t>(sampleRate * (static_cast<double>(windowMs) / 1000.0)));

    double previousEnergy = 0.0;
    bool armed = true;

    for (std::size_t start = 0; start < samples.size(); start += windowSize)
    {
        const auto end = std::min(samples.size(), start + windowSize);
        double energy = 0.0;

        for (auto i = start; i < end; ++i)
        {
            const auto value = static_cast<double>(samples[i]);
            energy += value * value;
        }

        energy = std::sqrt(energy / static_cast<double>(end - start));

        const auto rise = energy - previousEnergy;
        if (armed && energy >= transientThreshold && rise >= transientThreshold * 0.5)
        {
            ++result.detectedTransients;
            armed = false;
        }

        if (energy < transientThreshold * 0.35)
            armed = true;

        previousEnergy = energy;
    }

    return result;
}
} // namespace hflow::core

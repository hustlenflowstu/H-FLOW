#pragma once

#include "MusicalTime.h"

#include <cstdint>

namespace hflow::core
{
class ProjectSettings
{
public:
    double getBpm() const noexcept;
    TimeSignature getTimeSignature() const noexcept;

    bool setBpm(double bpm);
    bool setTimeSignature(unsigned int numerator,
                          unsigned int denominator);

    std::uint64_t barBeatToSample(
        std::uint64_t bar,
        double beat,
        double sampleRate) const;

    BarBeatPosition sampleToBarBeat(
        std::uint64_t sample,
        double sampleRate) const;

private:
    double bpm = 120.0;
    TimeSignature signature {};
};
}

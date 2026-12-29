#pragma once

#include <cstdint>

namespace hflow::core
{
struct TimeSignature
{
    unsigned int numerator = 4;
    unsigned int denominator = 4;
};

struct BarBeatPosition
{
    std::uint64_t bar = 1;
    double beat = 1.0;
};

class MusicalTime
{
public:
    // BPM is measured in quarter notes per minute.
    static std::uint64_t beatToSample(
        double beat,
        double bpm,
        double sampleRate);

    static double sampleToBeat(
        std::uint64_t sample,
        double bpm,
        double sampleRate);

    // Bar and beat positions are 1-based.
    static std::uint64_t barBeatToSample(
        std::uint64_t bar,
        double beat,
        double bpm,
        double sampleRate,
        TimeSignature signature);

    static BarBeatPosition sampleToBarBeat(
        std::uint64_t sample,
        double bpm,
        double sampleRate,
        TimeSignature signature);
};
}

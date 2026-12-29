#include "MusicalTime.h"

#include <cmath>
#include <limits>

namespace hflow::core
{
namespace
{
double samplesPerBeat(double bpm, double sampleRate,
                      unsigned int denominator)
{
    if (!std::isfinite(bpm) || !std::isfinite(sampleRate) ||
        bpm <= 0.0 || sampleRate <= 0.0 || denominator == 0)
        return 0.0;

    return sampleRate * 60.0 * 4.0 /
           (bpm * static_cast<double>(denominator));
}

bool validSignature(TimeSignature signature)
{
    return signature.numerator > 0 &&
           signature.denominator > 0;
}
}

std::uint64_t MusicalTime::beatToSample(
    double beat,
    double bpm,
    double sampleRate)
{
    if (!std::isfinite(beat) || !std::isfinite(bpm) ||
        !std::isfinite(sampleRate) ||
        beat < 0.0 || bpm <= 0.0 || sampleRate <= 0.0)
        return 0;

    const double result = beat * 60.0 * sampleRate / bpm;

    if (!std::isfinite(result) ||
        result >= static_cast<double>(
            std::numeric_limits<std::uint64_t>::max()))
        return 0;

    return static_cast<std::uint64_t>(std::llround(result));
}

double MusicalTime::sampleToBeat(
    std::uint64_t sample,
    double bpm,
    double sampleRate)
{
    if (!std::isfinite(bpm) || !std::isfinite(sampleRate) ||
        bpm <= 0.0 || sampleRate <= 0.0)
        return 0.0;

    return static_cast<double>(sample) * bpm /
           (60.0 * sampleRate);
}

std::uint64_t MusicalTime::barBeatToSample(
    std::uint64_t bar,
    double beat,
    double bpm,
    double sampleRate,
    TimeSignature signature)
{
    if (bar == 0 || !std::isfinite(beat) || beat < 1.0 ||
        !validSignature(signature))
        return 0;

    if (beat >= static_cast<double>(signature.numerator) + 1.0)
        return 0;

    const double beatIndex =
        static_cast<double>(bar - 1) * signature.numerator +
        (beat - 1.0);

    const double samples = beatIndex *
        samplesPerBeat(bpm, sampleRate, signature.denominator);

    if (!std::isfinite(samples) || samples < 0.0 ||
        samples >= static_cast<double>(
            std::numeric_limits<std::uint64_t>::max()))
        return 0;

    return static_cast<std::uint64_t>(std::llround(samples));
}

BarBeatPosition MusicalTime::sampleToBarBeat(
    std::uint64_t sample,
    double bpm,
    double sampleRate,
    TimeSignature signature)
{
    BarBeatPosition result;

    if (!validSignature(signature))
        return result;

    const double beatLength =
        samplesPerBeat(bpm, sampleRate, signature.denominator);

    if (beatLength <= 0.0)
        return result;

    const double totalBeats =
        static_cast<double>(sample) / beatLength;

    const double barIndex =
        std::floor(totalBeats / signature.numerator);

    if (!std::isfinite(barIndex) ||
        barIndex >= static_cast<double>(
            std::numeric_limits<std::uint64_t>::max() - 1))
        return result;

    result.bar = static_cast<std::uint64_t>(barIndex) + 1;

    result.beat = std::fmod(
        totalBeats, static_cast<double>(signature.numerator)) + 1.0;

    return result;
}
}

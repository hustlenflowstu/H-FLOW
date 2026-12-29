#include "ProjectSettings.h"

#include <cmath>

namespace hflow::core
{
double ProjectSettings::getBpm() const noexcept
{
    return bpm;
}

TimeSignature ProjectSettings::getTimeSignature() const noexcept
{
    return signature;
}

bool ProjectSettings::setBpm(double newBpm)
{
    if (!std::isfinite(newBpm) || newBpm < 20.0 || newBpm > 300.0)
        return false;

    bpm = newBpm;
    return true;
}

bool ProjectSettings::setTimeSignature(
    unsigned int numerator,
    unsigned int denominator)
{
    if (numerator == 0 || numerator > 32)
        return false;

    if (denominator == 0 || denominator > 32 ||
        (denominator & (denominator - 1)) != 0)
        return false;

    signature = { numerator, denominator };
    return true;
}

std::uint64_t ProjectSettings::barBeatToSample(
    std::uint64_t bar,
    double beat,
    double sampleRate) const
{
    return MusicalTime::barBeatToSample(
        bar, beat, bpm, sampleRate, signature);
}

BarBeatPosition ProjectSettings::sampleToBarBeat(
    std::uint64_t sample,
    double sampleRate) const
{
    return MusicalTime::sampleToBarBeat(
        sample, bpm, sampleRate, signature);
}
}

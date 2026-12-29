#include "../Source/Core/ProjectSettings.h"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace hflow::core;

void testDefaultSettings()
{
    ProjectSettings settings;

    assert(settings.getBpm() == 120.0);

    const auto signature = settings.getTimeSignature();
    assert(signature.numerator == 4);
    assert(signature.denominator == 4);

    std::cout << "PASS: Default project settings\n";
}

void testTempo()
{
    ProjectSettings settings;

    assert(settings.setBpm(140.0));
    assert(settings.getBpm() == 140.0);

    assert(!settings.setBpm(0.0));
    assert(!settings.setBpm(500.0));

    std::cout << "PASS: Tempo validation\n";
}

void testTimeSignature()
{
    ProjectSettings settings;

    assert(settings.setTimeSignature(3, 4));
    assert(settings.getTimeSignature().numerator == 3);

    assert(settings.setTimeSignature(6, 8));
    assert(settings.getTimeSignature().denominator == 8);

    assert(!settings.setTimeSignature(0, 4));
    assert(!settings.setTimeSignature(4, 3));

    std::cout << "PASS: Time signature validation\n";
}

void testBarBeatConversion()
{
    ProjectSettings settings;

    // 120 BPM, 48 kHz, 4/4:
    // Bar 1 beat 1 = sample 0.
    // Bar 1 beat 2 = sample 24,000.
    // Bar 2 beat 1 = sample 96,000.
    assert(settings.barBeatToSample(1, 1.0, 48000.0) == 0);
    assert(settings.barBeatToSample(1, 2.0, 48000.0) == 24000);
    assert(settings.barBeatToSample(2, 1.0, 48000.0) == 96000);

    const auto position =
        settings.sampleToBarBeat(96000, 48000.0);

    assert(position.bar == 2);
    assert(std::abs(position.beat - 1.0) < 0.000001);

    std::cout << "PASS: Bar and beat conversion\n";
}

void testThreeFourTiming()
{
    ProjectSettings settings;

    assert(settings.setTimeSignature(3, 4));

    // Three quarter-note beats per bar.
    assert(settings.barBeatToSample(2, 1.0, 48000.0) == 72000);

    std::cout << "PASS: 3/4 timing\n";
}

int main()
{
    testDefaultSettings();
    testTempo();
    testTimeSignature();
    testBarBeatConversion();
    testThreeFourTiming();

    std::cout << "\nAll ProjectSettings tests passed.\n";
    return 0;
}

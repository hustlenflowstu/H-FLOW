#include "../Source/Core/Arrangement.h"
#include "../Source/Core/MusicalTime.h"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace hflow::core;

void testAddClips()
{
    Arrangement arrangement;

    const auto first = arrangement.addClip(1, 100, 0, 48000);
    const auto second = arrangement.addClip(2, 200, 96000, 24000);

    assert(first != 0);
    assert(second != 0);
    assert(arrangement.getClipCount() == 2);

    std::cout << "PASS: Add clips\n";
}

void testMoveClip()
{
    Arrangement arrangement;
    const auto id = arrangement.addClip(1, 100, 0, 48000);

    assert(arrangement.moveClip(id, 96000));
    assert(arrangement.getClip(id)->startSample == 96000);

    std::cout << "PASS: Move clip\n";
}

void testTrimClip()
{
    Arrangement arrangement;
    const auto id = arrangement.addClip(1, 100, 0, 48000);

    assert(arrangement.trimClipStart(id, 12000));

    auto* clip = arrangement.getClip(id);
    assert(clip->startSample == 12000);
    assert(clip->sourceOffsetSamples == 12000);
    assert(clip->lengthSamples == 36000);

    assert(arrangement.trimClipEnd(id, 36000));
    assert(clip->lengthSamples == 24000);

    std::cout << "PASS: Trim clip\n";
}

void testSplitClip()
{
    Arrangement arrangement;
    const auto id = arrangement.addClip(1, 100, 0, 48000);

    const auto second = arrangement.splitClip(id, 24000);

    assert(second != 0);
    assert(arrangement.getClipCount() == 2);

    const auto* firstClip = arrangement.getClip(id);
    const auto* secondClip = arrangement.getClip(second);

    assert(firstClip->lengthSamples == 24000);
    assert(secondClip->startSample == 24000);
    assert(secondClip->sourceOffsetSamples == 24000);
    assert(secondClip->lengthSamples == 24000);

    std::cout << "PASS: Split clip\n";
}

void testMusicalTime()
{
    // At 120 BPM and 48 kHz, one beat is 24,000 samples.
    const auto sample = MusicalTime::beatToSample(1.0, 120.0, 48000.0);

    assert(sample == 24000);

    const auto beat = MusicalTime::sampleToBeat(sample, 120.0, 48000.0);
    assert(std::abs(beat - 1.0) < 0.000001);

    std::cout << "PASS: Musical time conversion\n";
}

void testInvalidClips()
{
    Arrangement arrangement;

    assert(arrangement.addClip(0, 100, 0, 48000) == 0);
    assert(arrangement.addClip(1, 0, 0, 48000) == 0);
    assert(arrangement.addClip(1, 100, 0, 0) == 0);

    std::cout << "PASS: Invalid clips rejected\n";
}

int main()
{
    testAddClips();
    testMoveClip();
    testTrimClip();
    testSplitClip();
    testMusicalTime();
    testInvalidClips();

    std::cout << "\nAll Arrangement tests passed.\n";
    return 0;
}

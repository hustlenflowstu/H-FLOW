#include "../Source/Core/AudioEngine.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using hflow::core::AudioEngine;

bool near(float a, float b)
{
    return std::abs(a - b) < 0.0001f;
}

void testMonoPlayback()
{
    AudioEngine engine;

    const std::vector<std::vector<float>> audio {
        { 0.2f, 0.4f, 0.6f, 0.8f }
    };

    assert(engine.loadAudio(audio, 44100.0));
    assert(engine.getSampleRate() == 44100.0);

    float left[4] {};
    float right[4] {};

    engine.play();
    engine.process(left, right, 4);

    for (int i = 0; i < 4; ++i)
    {
        assert(near(left[i], audio[0][i]));
        assert(near(right[i], audio[0][i]));
    }

    assert(!engine.isPlaying());
    std::cout << "PASS: Mono playback\n";
}

void testStereoPlayback()
{
    AudioEngine engine;

    const std::vector<std::vector<float>> audio {
        { 0.1f, 0.2f, 0.3f },
        { 0.7f, 0.6f, 0.5f }
    };

    assert(engine.loadAudio(audio, 48000.0));

    float left[3] {};
    float right[3] {};

    engine.play();
    engine.process(left, right, 3);

    for (int i = 0; i < 3; ++i)
    {
        assert(near(left[i], audio[0][i]));
        assert(near(right[i], audio[1][i]));
    }

    std::cout << "PASS: Stereo playback\n";
}

void testMixing()
{
    AudioEngine engine;

    const std::vector<std::vector<float>> audio {
        { 0.25f, 0.25f },
        { 0.50f, 0.50f }
    };

    assert(engine.loadAudio(audio, 44100.0));

    float left[2] { 0.1f, 0.1f };
    float right[2] { 0.1f, 0.1f };

    engine.play();
    engine.process(left, right, 2);

    assert(near(left[0], 0.35f));
    assert(near(right[0], 0.60f));

    std::cout << "PASS: Audio mixing\n";
}

void testStop()
{
    AudioEngine engine;

    const std::vector<std::vector<float>> audio {
        { 0.5f, 0.5f, 0.5f, 0.5f }
    };

    assert(engine.loadAudio(audio, 44100.0));

    float left[2] {};
    float right[2] {};

    engine.play();
    engine.process(left, right, 1);
    engine.stop();

    assert(!engine.isPlaying());

    const auto position = engine.getPosition();

    engine.process(left, right, 1);

    assert(engine.getPosition() == position);

    std::cout << "PASS: Stop control\n";
}

void testInvalidAudio()
{
    AudioEngine engine;

    assert(!engine.loadAudio({}, 44100.0));
    assert(!engine.loadAudio({ { 0.1f, 0.2f } }, 0.0));
    assert(!engine.loadAudio({ { 0.1f }, { 0.2f, 0.3f } }, 44100.0));

    std::cout << "PASS: Invalid audio rejection\n";
}

int main()
{
    testMonoPlayback();
    testStereoPlayback();
    testMixing();
    testStop();
    testInvalidAudio();

    std::cout << "\nAll AudioEngine tests passed.\n";
    return 0;
}

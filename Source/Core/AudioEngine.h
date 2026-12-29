#pragma once

#include <atomic>
#include <cstddef>
#include <vector>

namespace hflow::core
{
class AudioEngine
{
public:
    AudioEngine() = default;

    // Load audio while the engine is stopped.
    bool loadAudio(const std::vector<std::vector<float>>& channels,
                   double sampleRate);

    void play();
    void stop();

    // Mix the loaded audio into an existing output buffer.
    // Output buffers are separate left/right arrays.
    void process(float* left, float* right, std::size_t numSamples);

    bool isPlaying() const noexcept;
    double getSampleRate() const noexcept;
    std::size_t getPosition() const noexcept;

private:
    std::vector<std::vector<float>> audio;
    double sampleRateHz = 0.0;

    std::atomic<bool> playing { false };
    std::atomic<std::size_t> position { 0 };
};
}

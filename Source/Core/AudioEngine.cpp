#include "AudioEngine.h"

#include <algorithm>

namespace hflow::core
{
bool AudioEngine::loadAudio(const std::vector<std::vector<float>>& channels,
                            double sampleRate)
{
    stop();

    if (channels.empty() || sampleRate <= 0.0)
        return false;

    const auto length = channels.front().size();

    if (length == 0)
        return false;

    for (const auto& channel : channels)
        if (channel.size() != length)
            return false;

    audio = channels;
    sampleRateHz = sampleRate;
    position.store(0, std::memory_order_relaxed);

    return true;
}

void AudioEngine::play()
{
    if (audio.empty())
        return;

    if (position.load(std::memory_order_relaxed) >= audio.front().size())
        position.store(0, std::memory_order_relaxed);

    playing.store(true, std::memory_order_release);
}

void AudioEngine::stop()
{
    playing.store(false, std::memory_order_release);
}

void AudioEngine::process(float* left, float* right, std::size_t numSamples)
{
    if (left == nullptr || right == nullptr || !playing.load(std::memory_order_acquire))
        return;

    if (audio.empty())
        return;

    const auto length = audio.front().size();
    auto current = position.load(std::memory_order_relaxed);

    for (std::size_t i = 0; i < numSamples; ++i)
    {
        if (current >= length)
        {
            playing.store(false, std::memory_order_release);
            break;
        }

        const float l = audio[0][current];
        const float r = audio.size() > 1 ? audio[1][current] : l;

        left[i] += l;
        right[i] += r;

        ++current;
    }

    position.store(current, std::memory_order_relaxed);

    if (current >= length)
        playing.store(false, std::memory_order_release);
}

bool AudioEngine::isPlaying() const noexcept
{
    return playing.load(std::memory_order_acquire);
}

double AudioEngine::getSampleRate() const noexcept
{
    return sampleRateHz;
}

std::size_t AudioEngine::getPosition() const noexcept
{
    return position.load(std::memory_order_relaxed);
}
}

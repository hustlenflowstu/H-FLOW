#include "Arrangement.h"

#include <algorithm>
#include <limits>

namespace hflow::core
{
AudioClip* Arrangement::findClip(std::uint64_t clipId)
{
    const auto it = std::find_if(
        clips.begin(), clips.end(),
        [clipId](const AudioClip& clip)
        {
            return clip.id == clipId;
        });

    return it != clips.end() ? &(*it) : nullptr;
}

const AudioClip* Arrangement::findClip(std::uint64_t clipId) const
{
    const auto it = std::find_if(
        clips.begin(), clips.end(),
        [clipId](const AudioClip& clip)
        {
            return clip.id == clipId;
        });

    return it != clips.end() ? &(*it) : nullptr;
}

std::uint64_t Arrangement::addClip(
    std::uint64_t trackId,
    std::uint64_t sourceId,
    std::uint64_t startSample,
    std::uint64_t lengthSamples)
{
    if (trackId == 0 || sourceId == 0 || lengthSamples == 0)
        return 0;

    if (startSample >
        std::numeric_limits<std::uint64_t>::max() - lengthSamples)
        return 0;

    if (nextClipId == 0)
        return 0;

    AudioClip clip;
    clip.id = nextClipId++;
    clip.trackId = trackId;
    clip.sourceId = sourceId;
    clip.startSample = startSample;
    clip.lengthSamples = lengthSamples;

    clips.push_back(clip);
    return clip.id;
}

bool Arrangement::removeClip(std::uint64_t clipId)
{
    const auto it = std::find_if(
        clips.begin(), clips.end(),
        [clipId](const AudioClip& clip)
        {
            return clip.id == clipId;
        });

    if (it == clips.end())
        return false;

    clips.erase(it);
    return true;
}

bool Arrangement::moveClip(
    std::uint64_t clipId,
    std::uint64_t newStartSample)
{
    auto* clip = findClip(clipId);

    if (clip == nullptr)
        return false;

    if (newStartSample >
        std::numeric_limits<std::uint64_t>::max() - clip->lengthSamples)
        return false;

    clip->startSample = newStartSample;
    return true;
}

bool Arrangement::trimClipStart(
    std::uint64_t clipId,
    std::uint64_t newStartSample)
{
    auto* clip = findClip(clipId);

    if (clip == nullptr)
        return false;

    const auto oldEnd = clip->startSample + clip->lengthSamples;

    if (newStartSample < clip->startSample || newStartSample >= oldEnd)
        return false;

    const auto removedSamples = newStartSample - clip->startSample;

    if (clip->sourceOffsetSamples >
        std::numeric_limits<std::uint64_t>::max() - removedSamples)
        return false;

    clip->sourceOffsetSamples += removedSamples;
    clip->startSample = newStartSample;
    clip->lengthSamples = oldEnd - newStartSample;

    return true;
}

bool Arrangement::trimClipEnd(
    std::uint64_t clipId,
    std::uint64_t newEndSample)
{
    auto* clip = findClip(clipId);

    if (clip == nullptr)
        return false;

    const auto oldEnd = clip->startSample + clip->lengthSamples;

    if (newEndSample <= clip->startSample || newEndSample > oldEnd)
        return false;

    clip->lengthSamples = newEndSample - clip->startSample;
    return true;
}

std::uint64_t Arrangement::splitClip(
    std::uint64_t clipId,
    std::uint64_t splitSample)
{
    auto* original = findClip(clipId);

    if (original == nullptr || nextClipId == 0)
        return 0;

    const auto oldEnd = original->startSample + original->lengthSamples;

    if (splitSample <= original->startSample || splitSample >= oldEnd)
        return 0;

    const auto secondOffset =
        splitSample - original->startSample;

    if (original->sourceOffsetSamples >
        std::numeric_limits<std::uint64_t>::max() - secondOffset)
        return 0;

    AudioClip second = *original;
    second.id = nextClipId++;
    second.startSample = splitSample;
    second.sourceOffsetSamples += secondOffset;
    second.lengthSamples = oldEnd - splitSample;

    original->lengthSamples = secondOffset;

    clips.push_back(second);
    return second.id;
}

const AudioClip* Arrangement::getClip(std::uint64_t clipId) const
{
    return findClip(clipId);
}

const std::vector<AudioClip>& Arrangement::getClips() const noexcept
{
    return clips;
}

std::size_t Arrangement::getClipCount() const noexcept
{
    return clips.size();
}
}

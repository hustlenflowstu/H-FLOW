#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace hflow::core
{
struct AudioClip
{
    std::uint64_t id = 0;
    std::uint64_t trackId = 0;
    std::uint64_t sourceId = 0;

    std::uint64_t startSample = 0;
    std::uint64_t sourceOffsetSamples = 0;
    std::uint64_t lengthSamples = 0;
};

class Arrangement
{
public:
    std::uint64_t addClip(
        std::uint64_t trackId,
        std::uint64_t sourceId,
        std::uint64_t startSample,
        std::uint64_t lengthSamples);

    bool removeClip(std::uint64_t clipId);

    bool moveClip(
        std::uint64_t clipId,
        std::uint64_t newStartSample);

    bool trimClipStart(
        std::uint64_t clipId,
        std::uint64_t newStartSample);

    bool trimClipEnd(
        std::uint64_t clipId,
        std::uint64_t newEndSample);

    std::uint64_t splitClip(
        std::uint64_t clipId,
        std::uint64_t splitSample);

    const AudioClip* getClip(std::uint64_t clipId) const;

    const std::vector<AudioClip>& getClips() const noexcept;

    std::size_t getClipCount() const noexcept;

private:
    AudioClip* findClip(std::uint64_t clipId);
    const AudioClip* findClip(std::uint64_t clipId) const;

    std::vector<AudioClip> clips;
    std::uint64_t nextClipId = 1;
};
}

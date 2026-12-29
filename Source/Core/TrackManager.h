#pragma once

#include "TrackState.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace hflow::core
{
class TrackManager
{
public:
    explicit TrackManager(std::size_t initialCapacity = 32);

    std::uint64_t createTrack(const std::string& name = "Audio Track");
    bool removeTrack(std::uint64_t id);

    TrackState* getTrack(std::uint64_t id);
    const TrackState* getTrack(std::uint64_t id) const;

    std::size_t getTrackCount() const noexcept;
    std::size_t getInitialCapacity() const noexcept;

    const std::vector<TrackState>& getTracks() const noexcept;

private:
    std::vector<TrackState> tracks;
    std::size_t initialCapacity;
    std::uint64_t nextId = 1;
};
}

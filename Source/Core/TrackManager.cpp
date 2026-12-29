#include "TrackManager.h"

#include <algorithm>
#include <utility>

namespace hflow::core
{
TrackManager::TrackManager(std::size_t capacity)
    : initialCapacity(capacity)
{
    tracks.reserve(initialCapacity);
}

std::uint64_t TrackManager::createTrack(const std::string& name)
{
    TrackState track;
    track.id = nextId++;
    track.name = name.empty() ? "Audio Track" : name;

    tracks.push_back(std::move(track));
    return tracks.back().id;
}

bool TrackManager::removeTrack(std::uint64_t id)
{
    const auto it = std::find_if(
        tracks.begin(),
        tracks.end(),
        [id](const TrackState& track)
        {
            return track.id == id;
        });

    if (it == tracks.end())
        return false;

    tracks.erase(it);
    return true;
}

TrackState* TrackManager::getTrack(std::uint64_t id)
{
    const auto it = std::find_if(
        tracks.begin(),
        tracks.end(),
        [id](const TrackState& track)
        {
            return track.id == id;
        });

    return it != tracks.end() ? &(*it) : nullptr;
}

const TrackState* TrackManager::getTrack(std::uint64_t id) const
{
    const auto it = std::find_if(
        tracks.begin(),
        tracks.end(),
        [id](const TrackState& track)
        {
            return track.id == id;
        });

    return it != tracks.end() ? &(*it) : nullptr;
}

std::size_t TrackManager::getTrackCount() const noexcept
{
    return tracks.size();
}

std::size_t TrackManager::getInitialCapacity() const noexcept
{
    return initialCapacity;
}

const std::vector<TrackState>& TrackManager::getTracks() const noexcept
{
    return tracks;
}
}

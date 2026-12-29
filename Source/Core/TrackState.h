#pragma once

#include <cstdint>
#include <string>

namespace hflow::core
{
struct TrackState
{
    std::uint64_t id = 0;
    std::string name = "Audio Track";

    float volume = 1.0f;
    float pan = 0.0f;

    bool muted = false;
    bool solo = false;
    bool recordArmed = false;
};
}

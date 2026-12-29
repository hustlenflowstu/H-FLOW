#pragma once

#include "Arrangement.h"
#include "TrackState.h"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace hflow::core {

struct AudioSourceData {
    std::uint64_t id = 0;
    double sampleRate = 44100.0;
    std::vector<std::vector<float>> channels;
};

class PlaybackPlan {
public:
    bool build(const std::vector<AudioSourceData>& sources,
               const std::vector<TrackState>& tracks,
               const Arrangement& arrangement);

    bool isValid() const noexcept { return valid; }
    std::size_t getClipCount() const noexcept { return clips.size(); }

private:
    struct PreparedClip {
        std::size_t sourceIndex = 0;
        std::size_t trackIndex = 0;
        std::uint64_t startSample = 0;
        std::uint64_t sourceOffsetSamples = 0;
        std::uint64_t lengthSamples = 0;
    };

    std::vector<AudioSourceData> audioSources;
    std::vector<TrackState> trackStates;
    std::vector<PreparedClip> clips;
    bool valid = false;

    friend class MultitrackRenderer;
};

class MultitrackRenderer {
public:
    // Replaces the output contents. Call with a prepared, unchanged plan.
    static void render(const PlaybackPlan& plan,
                       float* outputLeft,
                       float* outputRight,
                       std::uint64_t timelineStartSample,
                       std::size_t numSamples,
                       double outputSampleRate) noexcept;
};

} // namespace hflow::core

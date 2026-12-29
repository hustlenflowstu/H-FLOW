#include "MultitrackRenderer.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <unordered_map>
#include <unordered_set>

namespace hflow::core {

bool PlaybackPlan::build(const std::vector<AudioSourceData>& sources,
                         const std::vector<TrackState>& tracks,
                         const Arrangement& arrangement)
{
    valid = false;
    audioSources.clear();
    trackStates.clear();
    clips.clear();

    std::unordered_map<std::uint64_t, std::size_t> sourceIndices;
    std::unordered_map<std::uint64_t, std::size_t> trackIndices;

    for (std::size_t i = 0; i < sources.size(); ++i) {
        const auto& source = sources[i];
        if (source.id == 0 || !(source.sampleRate > 0.0) ||
            !std::isfinite(source.sampleRate) || source.channels.empty())
            return false;

        if (!sourceIndices.emplace(source.id, i).second)
            return false;

        const auto channelLength = source.channels.front().size();
        for (const auto& channel : source.channels)
            if (channel.size() != channelLength)
                return false;
    }

    for (std::size_t i = 0; i < tracks.size(); ++i) {
        if (tracks[i].id == 0 ||
            !std::isfinite(tracks[i].volume) ||
            !std::isfinite(tracks[i].pan))
            return false;

        if (!trackIndices.emplace(tracks[i].id, i).second)
            return false;
    }

    audioSources = sources;
    trackStates = tracks;

    for (const auto& clip : arrangement.getClips()) {
        const auto sourceIt = sourceIndices.find(clip.sourceId);
        const auto trackIt = trackIndices.find(clip.trackId);

        if (sourceIt == sourceIndices.end() ||
            trackIt == trackIndices.end() ||
            clip.lengthSamples == 0)
            return false;

        clips.push_back({sourceIt->second, trackIt->second,
                         clip.startSample, clip.sourceOffsetSamples,
                         clip.lengthSamples});
    }

    valid = true;
    return true;
}

void MultitrackRenderer::render(const PlaybackPlan& plan,
                                float* outputLeft,
                                float* outputRight,
                                std::uint64_t timelineStartSample,
                                std::size_t numSamples,
                                double outputSampleRate) noexcept
{
    if (outputLeft == nullptr || outputRight == nullptr)
        return;

    std::fill_n(outputLeft, numSamples, 0.0f);
    std::fill_n(outputRight, numSamples, 0.0f);

    if (!plan.valid || !(outputSampleRate > 0.0) ||
        !std::isfinite(outputSampleRate))
        return;

    bool anySolo = false;
    for (const auto& track : plan.trackStates)
        anySolo = anySolo || track.solo;

    for (const auto& clip : plan.clips) {
        if (clip.trackIndex >= plan.trackStates.size() ||
            clip.sourceIndex >= plan.audioSources.size())
            continue;

        const auto& track = plan.trackStates[clip.trackIndex];
        const auto& source = plan.audioSources[clip.sourceIndex];

        if (track.muted || (anySolo && !track.solo))
            continue;

        const double ratio = source.sampleRate / outputSampleRate;
        const double gain = std::max(0.0, static_cast<double>(track.volume));
        const double pan = std::clamp(static_cast<double>(track.pan), -1.0, 1.0);

        // Centre pan preserves unity gain. Moving pan reduces the
        // opposite channel progressively (balance-style panning).
        const double leftPan = pan > 0.0 ? 1.0 - pan : 1.0;
        const double rightPan = pan < 0.0 ? 1.0 + pan : 1.0;

        for (std::size_t frame = 0; frame < numSamples; ++frame) {
            if (timelineStartSample > std::numeric_limits<std::uint64_t>::max() - frame)
                break;

            const std::uint64_t timelineSample = timelineStartSample + frame;
            if (timelineSample < clip.startSample)
                continue;

            const std::uint64_t relativeSample = timelineSample - clip.startSample;
            if (relativeSample >= clip.lengthSamples)
                continue;

            // Clip offsets are stored in timeline samples.
            // Convert the complete timeline-relative position to source samples.
            const double sourcePosition =
                (static_cast<double>(clip.sourceOffsetSamples) +
                 static_cast<double>(relativeSample)) * ratio;

            const auto& leftChannel = source.channels[0];
            if (sourcePosition < 0.0 ||
                sourcePosition >= static_cast<double>(leftChannel.size()))
                continue;

            const auto index0 = static_cast<std::size_t>(sourcePosition);
            const auto index1 = std::min(index0 + 1, leftChannel.size() - 1);
            const float fraction = static_cast<float>(sourcePosition - index0);

            const float sampleL = leftChannel[index0] +
                (leftChannel[index1] - leftChannel[index0]) * fraction;

            float sampleR = sampleL;
            if (source.channels.size() > 1) {
                const auto& rightChannel = source.channels[1];
                if (index0 >= rightChannel.size())
                    continue;
                const auto rightIndex1 = std::min(index1, rightChannel.size() - 1);
                sampleR = rightChannel[index0] +
                    (rightChannel[rightIndex1] - rightChannel[index0]) * fraction;
            }

            outputLeft[frame] += static_cast<float>(sampleL * gain * leftPan);
            outputRight[frame] += static_cast<float>(sampleR * gain * rightPan);
        }
    }
}

} // namespace hflow::core

#include "Core/MultitrackRenderer.h"

#include <cmath>
#include <iostream>
#include <vector>

namespace {
int failures = 0;

void check(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        ++failures;
    }
}

bool near(float a, float b, float tolerance = 0.0001f)
{
    return std::abs(a - b) <= tolerance;
}
}

int main()
{
    using namespace hflow::core;

    AudioSourceData kick;
    kick.id = 1;
    kick.sampleRate = 44100.0;
    kick.channels = {{1, 1, 1, 1, 1, 1, 1, 1}};

    AudioSourceData bass;
    bass.id = 2;
    bass.sampleRate = 44100.0;
    bass.channels = {{0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f}};

    TrackState kickTrack;
    kickTrack.id = 10;
    kickTrack.volume = 0.5f;

    TrackState bassTrack;
    bassTrack.id = 20;
    bassTrack.volume = 1.0f;

    Arrangement arrangement;
    arrangement.addClip(10, 1, 0, 4);
    arrangement.addClip(20, 2, 2, 4);

    PlaybackPlan plan;
    check(plan.build({kick, bass}, {kickTrack, bassTrack}, arrangement),
          "build valid playback plan");
    check(plan.getClipCount() == 2, "plan contains two clips");

    float left[8] {};
    float right[8] {};
    MultitrackRenderer::render(plan, left, right, 0, 8, 44100.0);

    check(near(left[0], 0.5f), "first track starts at timeline zero");
    check(near(left[1], 0.5f), "first track continues");
    check(near(left[2], 1.0f), "overlapping tracks are mixed");
    check(near(left[4], 0.5f), "first clip ends at its length");
    check(near(left[6], 0.0f), "output is silent after clips end");

    // Mute and solo behavior.
    kickTrack.muted = true;
    check(plan.build({kick, bass}, {kickTrack, bassTrack}, arrangement),
          "rebuild plan with mute");
    MultitrackRenderer::render(plan, left, right, 0, 8, 44100.0);
    check(near(left[0], 0.0f), "muted track produces no output");
    check(near(left[2], 0.5f), "unmuted track remains audible");

    kickTrack.muted = false;
    kickTrack.solo = true;
    check(plan.build({kick, bass}, {kickTrack, bassTrack}, arrangement),
          "rebuild plan with solo");
    MultitrackRenderer::render(plan, left, right, 0, 8, 44100.0);
    check(near(left[2], 0.5f), "solo excludes other tracks");


   // Resampling and trimmed clip offsets across different sample rates.
   AudioSourceData resampled;
   resampled.id = 3;
   resampled.sampleRate = 44100.0;
   resampled.channels = {{0, 1, 2, 3, 4, 5, 6, 7}};

   TrackState resampledTrack;
   resampledTrack.id = 30;

   Arrangement resampledArrangement;
   const auto resampledClip =
       resampledArrangement.addClip(30, 3, 0, 8);

   check(resampledClip != 0, "create resampling test clip");
   check(resampledArrangement.trimClipStart(resampledClip, 1),
         "trim resampling test clip");

   PlaybackPlan resampledPlan;
   check(resampledPlan.build(
             {resampled}, {resampledTrack}, resampledArrangement),
         "build resampling playback plan");

   float resampledLeft[3] {};
   float resampledRight[3] {};

   MultitrackRenderer::render(
       resampledPlan,
       resampledLeft,
       resampledRight,
       1,
       3,
       48000.0);

   check(near(resampledLeft[0], 0.91875f, 0.001f),
         "trim offset converts timeline samples to source samples");
   check(near(resampledLeft[1], 1.8375f, 0.001f),
         "resampling advances at the correct source rate");

   // Unknown track/source references must be rejected.
    Arrangement invalidArrangement;
    invalidArrangement.addClip(999, 1, 0, 4);
    check(!plan.build({kick}, {kickTrack}, invalidArrangement),
          "reject clip referencing missing track");

    if (failures == 0)
        std::cout << "All multitrack renderer tests passed.\n";

    return failures == 0 ? 0 : 1;
}

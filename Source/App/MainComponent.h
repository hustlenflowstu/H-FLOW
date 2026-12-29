
#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "../Core/SampleAnalyzer.h"
#include "../Core/TrackManager.h"
#include "../Core/Arrangement.h"
#include "../Core/ProjectSettings.h"
#include "../Core/MultitrackRenderer.h"

#include <atomic>
#include <cstdint>
#include <memory>
#include <vector>

namespace hflow::app
{
class MainComponent final : public juce::AudioAppComponent
{
public:
    MainComponent();
    ~MainComponent() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;
    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    enum class Workspace
    {
        studio,
        soundToMusic
    };

    void showWorkspace(Workspace workspace);
    void importSound();
    void importStudioAudio();
    void rebuildStudioPlaybackPlan();
    void detectSlices();
    void previewSlice(int index);
    void exportSlices();
    void setStatus(const juce::String& message);
    void drawWaveform(juce::Graphics& graphics, juce::Rectangle<float> area);
    void drawStudio(juce::Graphics& graphics);
    void drawSoundToMusic(juce::Graphics& graphics);

    // Workspace navigation
    juce::TextButton studioButton { "STUDIO" };
    juce::TextButton soundToMusicButton { "SOUND TO MUSIC" };

    // Studio transport
    juce::TextButton playButton { "PLAY" };
    juce::TextButton recordButton { "RECORD" };
    juce::TextButton studioStopButton { "STOP" };
    juce::Label bpmLabel;
    juce::Slider bpmSlider;

    // Studio track controls
    juce::TextButton addTrackButton { "+ ADD TRACK" };
    juce::TextButton addAudioTrackButton { "AUDIO" };
    juce::TextButton addBeatTrackButton { "BEAT" };
    juce::TextButton add808TrackButton { "808" };
    juce::TextButton addMelodyTrackButton { "MELODY" };
    juce::TextButton addVocalTrackButton { "VOCAL" };
    juce::TextButton importStudioButton { "IMPORT AUDIO" };

    // Existing Sound to Music interface
    juce::Label brandLabel;
    juce::Label taglineLabel;
    juce::Label statusLabel;
    juce::Label sensitivityLabel;

    juce::TextButton importButton { "IMPORT SOUND" };
    juce::TextButton detectButton { "AUTO SLICE" };
    juce::TextButton previewButton { "PREVIEW FIRST" };
    juce::TextButton stopButton { "STOP" };
    juce::TextButton exportButton { "EXPORT SLICES" };

    juce::Slider sensitivitySlider;

    // Core project systems
    hflow::core::TrackManager trackManager;
    hflow::core::Arrangement arrangement;
    hflow::core::ProjectSettings projectSettings;
    std::vector<hflow::core::AudioSourceData> studioAudioSources;
    std::vector<std::unique_ptr<hflow::core::PlaybackPlan>> retainedPlaybackPlans;
    std::atomic<const hflow::core::PlaybackPlan*> activePlaybackPlan { nullptr };
    std::atomic<bool> studioPlaying { false };
    std::atomic<std::uint64_t> studioTimelineCursor { 0 };
    std::uint64_t nextStudioSourceId = 1;
    std::uint64_t selectedTrackId = 0;

    Workspace currentWorkspace = Workspace::studio;

    // Audio systems
    juce::AudioFormatManager formatManager;
    juce::AudioDeviceManager deviceManager;
    juce::CriticalSection audioBufferLock;

    juce::AudioBuffer<float> loadedAudio;
    double loadedSampleRate = 0.0;
    double deviceSampleRate = 44100.0;
    double playbackPosition = 0.0;
    int playbackEnd = 0;
    bool isPlaying = false;
    int selectedSlice = 0;

    std::vector<int> slicePoints;
    juce::String loadedFileName;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
}

#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "../Core/SampleAnalyzer.h"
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
    void importSound();
    void detectSlices();
    void previewSlice(int index);
    void exportSlices();
    void setStatus(const juce::String& message);
    void drawWaveform(juce::Graphics& graphics, juce::Rectangle<float> area);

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
} // namespace hflow::app

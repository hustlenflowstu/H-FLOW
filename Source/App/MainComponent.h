#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include "../Core/SampleAnalyzer.h"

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
    void importAndAnalyzeSound();
    void setStatus(const juce::String& message);

    juce::Label brandLabel;
    juce::Label taglineLabel;
    juce::Label statusLabel;
    juce::TextButton importButton { "IMPORT SOUND" };
    juce::TextButton recordButton { "RECORD (NEXT MILESTONE)" };
    juce::TextButton transformButton { "ANALYZE SOUND" };
    juce::TextButton beatButton { "BEAT MAKER (PLANNED)" };
    juce::TextButton mixButton { "AUTO MIX (PLANNED)" };
    juce::TextButton masterButton { "AUTO MASTER (PLANNED)" };
    juce::AudioFormatManager formatManager;
    juce::AudioDeviceManager deviceManager;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
} // namespace hflow::app

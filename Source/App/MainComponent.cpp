#include "MainComponent.h"

namespace
{
const juce::Colour backgroundColour { 0xff09090b };
const juce::Colour panelColour { 0xff151519 };
const juce::Colour orangeColour { 0xffff6b00 };
const juce::Colour textColour { 0xfff4f4f5 };
const juce::Colour mutedColour { 0xffa1a1aa };

void styleButton(juce::TextButton& button, bool primary = false)
{
    button.setColour(juce::TextButton::buttonColourId, primary ? orangeColour : panelColour);
    button.setColour(juce::TextButton::textColourOffId, textColour);
    button.setColour(juce::TextButton::buttonOnColourId, orangeColour.brighter(0.12f));
    button.setColour(juce::TextButton::textColourOnId, textColour);
}
}

namespace hflow::app
{
MainComponent::MainComponent()
{
    formatManager.registerBasicFormats();

    brandLabel.setText("H-FLOW", juce::dontSendNotification);
    brandLabel.setFont(juce::FontOptions(38.0f, juce::Font::bold));
    brandLabel.setColour(juce::Label::textColourId, orangeColour);
    addAndMakeVisible(brandLabel);

    taglineLabel.setText("YOUR POCKET MUSIC STUDIO  •  HF COMMUNITY",
                         juce::dontSendNotification);
    taglineLabel.setFont(juce::FontOptions(13.0f));
    taglineLabel.setColour(juce::Label::textColourId, mutedColour);
    addAndMakeVisible(taglineLabel);

    styleButton(importButton, true);
    styleButton(recordButton);
    styleButton(transformButton, true);
    styleButton(beatButton);
    styleButton(mixButton);
    styleButton(masterButton);

    addAndMakeVisible(importButton);
    addAndMakeVisible(recordButton);
    addAndMakeVisible(transformButton);
    addAndMakeVisible(beatButton);
    addAndMakeVisible(mixButton);
    addAndMakeVisible(masterButton);

    importButton.onClick = [this] { importAndAnalyzeSound(); };
    transformButton.onClick = [this] { importAndAnalyzeSound(); };

    recordButton.setEnabled(false);
    beatButton.setEnabled(false);
    mixButton.setEnabled(false);
    masterButton.setEnabled(false);

    statusLabel.setText("Prototype ready. Import a WAV or AIFF file to inspect it.",
                         juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, mutedColour);
    statusLabel.setFont(juce::FontOptions(14.0f));
    addAndMakeVisible(statusLabel);

    setSize(1180, 760);
    setAudioChannels(2, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int, double) {}

void MainComponent::getNextAudioBlock(
    const juce::AudioSourceChannelInfo& info)
{
    if (info.buffer == nullptr)
        return;

    // Safe silent output for the initial application prototype.
    // Input monitoring and recording will be implemented separately.
    info.clearActiveBufferRegion();
}

void MainComponent::releaseResources() {}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColour);

    g.setColour(orangeColour.withAlpha(0.75f));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 12.0f, 1.5f);

    g.setColour(panelColour);
    g.fillRoundedRectangle(28.0f, 132.0f, static_cast<float>(getWidth() - 56), 500.0f, 14.0f);

    g.setColour(textColour);
    g.setFont(juce::FontOptions(23.0f, juce::Font::bold));
    g.drawText("Create something from any sound.", 58, 164, getWidth() - 116, 34,
               juce::Justification::centredLeft);

    g.setColour(mutedColour);
    g.setFont(juce::FontOptions(14.0f));
    g.drawText("Sound to Music is the first feature being developed. Import a recording to begin.",
               58, 202, getWidth() - 116, 28, juce::Justification::centredLeft);

    const auto cardY = 278.0f;
    const auto cardW = (static_cast<float>(getWidth()) - 150.0f) / 3.0f;
    const juce::StringArray names { "DRUM", "808", "MELODY", "FX", "ONE-SHOT", "LOOP" };
    for (int i = 0; i < names.size(); ++i)
    {
        const auto col = i % 3;
        const auto row = i / 3;
        const auto x = 58.0f + static_cast<float>(col) * (cardW + 17.0f);
        const auto y = cardY + static_cast<float>(row) * 112.0f;
        g.setColour(backgroundColour.brighter(0.04f));
        g.fillRoundedRectangle(x, y, cardW, 92.0f, 9.0f);
        g.setColour(orangeColour.withAlpha(0.9f));
        g.drawRoundedRectangle(x, y, cardW, 92.0f, 9.0f, 1.0f);
        g.setColour(textColour);
        g.setFont(juce::FontOptions(17.0f, juce::Font::bold));
        g.drawText(names[i], static_cast<int>(x), static_cast<int>(y + 12.0f),
                   static_cast<int>(cardW), 28, juce::Justification::centred);
        g.setColour(mutedColour);
        g.setFont(juce::FontOptions(11.5f));
        g.drawText("Planned transformation", static_cast<int>(x), static_cast<int>(y + 43.0f),
                   static_cast<int>(cardW), 22, juce::Justification::centred);
    }
}

void MainComponent::resized()
{
    brandLabel.setBounds(34, 22, 300, 54);
    taglineLabel.setBounds(38, 78, 500, 24);

    importButton.setBounds(58, 232, 170, 34);
    transformButton.setBounds(240, 232, 190, 34);

    recordButton.setBounds(58, 650, 210, 38);
    beatButton.setBounds(280, 650, 210, 38);
    mixButton.setBounds(502, 650, 210, 38);
    masterButton.setBounds(724, 650, 210, 38);
    statusLabel.setBounds(58, 700, getWidth() - 116, 28);
}

void MainComponent::setStatus(const juce::String& message)
{
    statusLabel.setText(message, juce::dontSendNotification);
}

void MainComponent::importAndAnalyzeSound()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Choose a sound to analyze", juce::File{}, "*.wav;*.aif;*.aiff");

    chooser->launchAsync(juce::FileBrowserComponent::openMode
                         | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& result)
        {
            const auto file = result.getResult();
            if (!file.existsAsFile())
                return;

            std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
            if (reader == nullptr)
            {
                setStatus("Could not open this audio file.");
                return;
            }

            const auto length = static_cast<int>(juce::jmin<juce::int64>(
                reader->lengthInSamples, 30 * static_cast<juce::int64>(reader->sampleRate)));
            if (length <= 0)
            {
                setStatus("The selected file contains no readable audio.");
                return;
            }

            juce::AudioBuffer<float> audio(static_cast<int>(reader->numChannels), length);
            reader->read(&audio, 0, length, 0, true, true);

            std::vector<float> mono(static_cast<std::size_t>(length), 0.0f);
            for (int sample = 0; sample < length; ++sample)
            {
                float sum = 0.0f;
                for (int channel = 0; channel < audio.getNumChannels(); ++channel)
                    sum += audio.getSample(channel, sample);
                mono[static_cast<std::size_t>(sample)] = sum / static_cast<float>(audio.getNumChannels());
            }

            const auto analysis = core::SampleAnalyzer::analyzeMono(
                mono, reader->sampleRate);

            setStatus("Analyzed " + file.getFileName()
                + "  |  " + juce::String(analysis.durationSeconds, 2) + " s"
                + "  |  Peak " + juce::String(analysis.peak, 3)
                + "  |  RMS " + juce::String(analysis.rms, 3)
                + "  |  Candidate transients " + juce::String(static_cast<int>(analysis.detectedTransients))
                + "  |  Prototype analysis only.");
        });
}
} // namespace hflow::app

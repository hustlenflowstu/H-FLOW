#include "MainComponent.h"

#include <cstdint>

namespace
{
const juce::Colour backgroundColour { 0xff09090b };
const juce::Colour panelColour      { 0xff151519 };
const juce::Colour orangeColour     { 0xffff6b00 };
const juce::Colour textColour       { 0xfff4f4f5 };
const juce::Colour mutedColour      { 0xffa1a1aa };
const juce::Colour waveformColour  { 0xffff8a32 };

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

    taglineLabel.setText("YOUR POCKET MUSIC STUDIO  •  HF COMMUNITY", juce::dontSendNotification);
    taglineLabel.setFont(juce::FontOptions(13.0f));
    taglineLabel.setColour(juce::Label::textColourId, mutedColour);
    addAndMakeVisible(taglineLabel);

    styleButton(importButton, true);
    styleButton(detectButton, true);
    styleButton(previewButton);
    styleButton(stopButton);
    styleButton(exportButton);

    addAndMakeVisible(importButton);
    addAndMakeVisible(detectButton);
    addAndMakeVisible(previewButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(exportButton);

    importButton.onClick = [this] { importSound(); };
    detectButton.onClick = [this] { detectSlices(); };
    previewButton.onClick = [this] { previewSlice(0); };
    stopButton.onClick = [this]
    {
        const juce::ScopedLock lock(audioBufferLock);
        isPlaying = false;
        setStatus("Playback stopped.");
    };
    exportButton.onClick = [this] { exportSlices(); };

    sensitivityLabel.setText("SENSITIVITY", juce::dontSendNotification);
    sensitivityLabel.setFont(juce::FontOptions(12.0f, juce::Font::bold));
    sensitivityLabel.setColour(juce::Label::textColourId, mutedColour);
    addAndMakeVisible(sensitivityLabel);

    sensitivitySlider.setSliderStyle(juce::Slider::LinearHorizontal);
    sensitivitySlider.setRange(0.05, 0.60, 0.01);
    sensitivitySlider.setValue(0.22);
    sensitivitySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 22);
    sensitivitySlider.setColour(juce::Slider::trackColourId, orangeColour);
    sensitivitySlider.setColour(juce::Slider::thumbColourId, orangeColour);
    sensitivitySlider.setColour(juce::Slider::textBoxTextColourId, textColour);
    sensitivitySlider.setColour(juce::Slider::textBoxBackgroundColourId, panelColour);
    addAndMakeVisible(sensitivitySlider);

    statusLabel.setText("Import a WAV or AIFF recording to turn it into slices.", juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, mutedColour);
    statusLabel.setFont(juce::FontOptions(13.0f));
    addAndMakeVisible(statusLabel);

    detectButton.setEnabled(false);
    previewButton.setEnabled(false);
    stopButton.setEnabled(false);
    exportButton.setEnabled(false);

    setSize(1180, 760);
    setAudioChannels(0, 2);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
}

void MainComponent::prepareToPlay(int, double sampleRate)
{
    deviceSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& info)
{
    if (info.buffer == nullptr)
        return;

    info.clearActiveBufferRegion();
    const juce::ScopedLock lock(audioBufferLock);

    if (! isPlaying || loadedAudio.getNumSamples() == 0 || loadedSampleRate <= 0.0)
        return;

    const auto outputChannels = info.buffer->getNumChannels();
    const auto sourceChannels = loadedAudio.getNumChannels();
    const auto ratio = loadedSampleRate / deviceSampleRate;

    for (int i = 0; i < info.numSamples; ++i)
    {
        if (playbackPosition >= static_cast<double>(playbackEnd))
        {
            isPlaying = false;
            break;
        }

        const auto sourceIndex = juce::jlimit(0, loadedAudio.getNumSamples() - 1,
                                             static_cast<int>(playbackPosition));
        const auto nextIndex = juce::jmin(sourceIndex + 1, loadedAudio.getNumSamples() - 1);
        const auto fraction = static_cast<float>(playbackPosition - static_cast<double>(sourceIndex));

        for (int channel = 0; channel < outputChannels; ++channel)
        {
            const auto sourceChannel = juce::jmin(channel, sourceChannels - 1);
            const auto a = loadedAudio.getSample(sourceChannel, sourceIndex);
            const auto b = loadedAudio.getSample(sourceChannel, nextIndex);
            info.buffer->setSample(channel, info.startSample + i, a + (b - a) * fraction);
        }

        playbackPosition += ratio;
    }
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
    g.drawText("Turn any recording into playable sounds.", 58, 158, getWidth() - 116, 34,
               juce::Justification::centredLeft);

    g.setColour(mutedColour);
    g.setFont(juce::FontOptions(13.0f));
    g.drawText("Import a sound, detect its hits, preview each slice and export a drum kit.",
               58, 194, getWidth() - 116, 24, juce::Justification::centredLeft);

    const juce::Rectangle<float> waveformArea { 58.0f, 300.0f,
                                                static_cast<float>(getWidth() - 116), 245.0f };
    g.setColour(backgroundColour.brighter(0.035f));
    g.fillRoundedRectangle(waveformArea, 9.0f);
    g.setColour(juce::Colour(0xff303036));
    g.drawRoundedRectangle(waveformArea, 9.0f, 1.0f);

    drawWaveform(g, waveformArea.reduced(10.0f));

    g.setColour(mutedColour);
    g.setFont(juce::FontOptions(11.0f));
    const auto sliceCount = slicePoints.size() > 1 ? static_cast<int>(slicePoints.size() - 1) : 0;
    g.drawText(loadedFileName.isEmpty() ? "NO AUDIO LOADED" : loadedFileName,
               60, 265, getWidth() - 300, 22, juce::Justification::centredLeft);
    g.drawText(juce::String(sliceCount) + " SLICES", getWidth() - 180, 265, 120, 22,
               juce::Justification::centredRight);

    g.setColour(mutedColour);
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("SOUND TO DRUM  /  v0.2.0 DEVELOPMENT", 58, 570, getWidth() - 116, 22,
               juce::Justification::centredLeft);
}

void MainComponent::drawWaveform(juce::Graphics& g, juce::Rectangle<float> area)
{
    const juce::ScopedLock lock(audioBufferLock);
    if (loadedAudio.getNumSamples() <= 0 || loadedAudio.getNumChannels() <= 0)
    {
        g.setColour(mutedColour.withAlpha(0.65f));
        g.setFont(juce::FontOptions(14.0f));
        g.drawText("IMPORT SOUND TO VIEW WAVEFORM", area.toNearestInt(), juce::Justification::centred);
        return;
    }

    const auto samples = loadedAudio.getNumSamples();
    const auto columns = juce::jmax(1, static_cast<int>(area.getWidth()));
    const auto centreY = area.getCentreY();
    const auto halfHeight = area.getHeight() * 0.43f;
    g.setColour(juce::Colour(0xff34343b));
    g.drawHorizontalLine(static_cast<int>(centreY), area.getX(), area.getRight());

    juce::Path waveform;
    for (int x = 0; x < columns; ++x)
    {
        const auto start = static_cast<int>((static_cast<std::int64_t>(x) * samples) / columns);
        const auto end = juce::jmax(start + 1, static_cast<int>((static_cast<std::int64_t>(x + 1) * samples) / columns));
        float peak = 0.0f;
        for (int sample = start; sample < juce::jmin(end, samples); ++sample)
        {
            float mono = 0.0f;
            for (int channel = 0; channel < loadedAudio.getNumChannels(); ++channel)
                mono += loadedAudio.getSample(channel, sample);
            mono /= static_cast<float>(loadedAudio.getNumChannels());
            peak = juce::jmax(peak, std::abs(mono));
        }
        const auto height = juce::jmax(1.0f, peak * halfHeight);
        const auto px = area.getX() + static_cast<float>(x);
        g.setColour(waveformColour.withAlpha(0.85f));
        g.drawLine(px, centreY - height, px, centreY + height, 1.0f);
    }

    if (slicePoints.size() > 2)
    {
        g.setColour(juce::Colours::white.withAlpha(0.8f));
        for (std::size_t i = 1; i + 1 < slicePoints.size(); ++i)
        {
            const auto x = area.getX() + area.getWidth()
                * (static_cast<float>(slicePoints[i]) / static_cast<float>(samples));
            g.drawVerticalLine(static_cast<int>(x), area.getY(), area.getBottom());
        }
    }
}

void MainComponent::resized()
{
    brandLabel.setBounds(34, 22, 300, 54);
    taglineLabel.setBounds(38, 78, 500, 24);
    importButton.setBounds(58, 232, 170, 36);
    detectButton.setBounds(240, 232, 150, 36);
    previewButton.setBounds(402, 232, 150, 36);
    stopButton.setBounds(564, 232, 90, 36);
    exportButton.setBounds(666, 232, 160, 36);
    sensitivityLabel.setBounds(850, 229, 110, 20);
    sensitivitySlider.setBounds(850, 246, 260, 28);
    statusLabel.setBounds(58, 650, getWidth() - 116, 32);
}

void MainComponent::setStatus(const juce::String& message)
{
    statusLabel.setText(message, juce::dontSendNotification);
}

void MainComponent::importSound()
{
    auto chooser = std::make_shared<juce::FileChooser>(
        "Choose a sound", juce::File{}, "*.wav;*.aif;*.aiff");

    chooser->launchAsync(juce::FileBrowserComponent::openMode
                         | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser](const juce::FileChooser& result)
        {
            const auto file = result.getResult();
            if (! file.existsAsFile())
                return;

            std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
            if (reader == nullptr)
            {
                setStatus("Could not open this audio file.");
                return;
            }

            constexpr double maxImportSeconds = 120.0;
            const auto maxSamples = static_cast<juce::int64>(maxImportSeconds * reader->sampleRate);
            const auto length = static_cast<int>(juce::jmin(reader->lengthInSamples, maxSamples));
            if (length <= 0 || reader->numChannels == 0)
            {
                setStatus("The selected file contains no readable audio.");
                return;
            }

            juce::AudioBuffer<float> newAudio(static_cast<int>(reader->numChannels), length);
            reader->read(&newAudio, 0, length, 0, true, true);

            {
                const juce::ScopedLock lock(audioBufferLock);
                isPlaying = false;
                loadedAudio = std::move(newAudio);
                loadedSampleRate = reader->sampleRate;
                playbackPosition = 0.0;
                playbackEnd = 0;
                slicePoints.clear();
                slicePoints.push_back(0);
                slicePoints.push_back(length);
                selectedSlice = 0;
                loadedFileName = file.getFileName();
            }

            detectButton.setEnabled(true);
            previewButton.setEnabled(true);
            stopButton.setEnabled(false);
            exportButton.setEnabled(false);
            setStatus("Loaded " + file.getFileName() + "  |  "
                      + juce::String(static_cast<double>(length) / reader->sampleRate, 2)
                      + " seconds. Select AUTO SLICE to detect hits.");
            repaint();
        });
}

void MainComponent::detectSlices()
{
    const juce::ScopedLock lock(audioBufferLock);
    const auto sampleCount = loadedAudio.getNumSamples();
    const auto channels = loadedAudio.getNumChannels();
    if (sampleCount <= 0 || channels <= 0 || loadedSampleRate <= 0.0)
    {
        setStatus("Import a sound before slicing.");
        return;
    }

    const auto blockSize = juce::jmax(64, static_cast<int>(loadedSampleRate * 0.010));
    const auto minGap = juce::jmax(blockSize * 6, static_cast<int>(loadedSampleRate * 0.075));
    std::vector<float> envelope;
    envelope.reserve(static_cast<std::size_t>((sampleCount + blockSize - 1) / blockSize));
    float maxPeak = 0.0f;

    for (int start = 0; start < sampleCount; start += blockSize)
    {
        const auto end = juce::jmin(start + blockSize, sampleCount);
        float peak = 0.0f;
        for (int i = start; i < end; ++i)
        {
            for (int channel = 0; channel < channels; ++channel)
                peak = juce::jmax(peak, std::abs(loadedAudio.getSample(channel, i)));
        }
        envelope.push_back(peak);
        maxPeak = juce::jmax(maxPeak, peak);
    }

    const auto threshold = juce::jmax(0.008f, maxPeak * static_cast<float>(sensitivitySlider.getValue()));
    std::vector<int> detected { 0 };
    int lastSlice = -minGap;
    bool wasAbove = false;

    for (std::size_t block = 1; block < envelope.size(); ++block)
    {
        const auto above = envelope[block] >= threshold;
        if (above && ! wasAbove)
        {
            const auto candidate = juce::jmax(0, static_cast<int>(block) * blockSize
                                                  - static_cast<int>(loadedSampleRate * 0.003));
            if (candidate - lastSlice >= minGap && candidate > static_cast<int>(loadedSampleRate * 0.02))
            {
                detected.push_back(candidate);
                lastSlice = candidate;
            }
        }
        wasAbove = above;
    }

    detected.push_back(sampleCount);
    slicePoints = std::move(detected);
    selectedSlice = 0;
    isPlaying = false;

    const auto count = static_cast<int>(slicePoints.size()) - 1;
    setStatus("Detected " + juce::String(count) + " candidate slices. Adjust sensitivity and run AUTO SLICE again if needed.");
    previewButton.setEnabled(count > 0);
    exportButton.setEnabled(count > 0);
    stopButton.setEnabled(false);
    repaint();
}

void MainComponent::previewSlice(int index)
{
    const juce::ScopedLock lock(audioBufferLock);
    if (slicePoints.size() < 2 || index < 0 || index >= static_cast<int>(slicePoints.size()) - 1)
    {
        setStatus("No slice available. Import audio and run AUTO SLICE first.");
        return;
    }

    selectedSlice = index;
    playbackPosition = static_cast<double>(slicePoints[static_cast<std::size_t>(index)]);
    playbackEnd = slicePoints[static_cast<std::size_t>(index + 1)];
    isPlaying = true;
    stopButton.setEnabled(true);
    setStatus("Previewing slice " + juce::String(index + 1) + " of "
              + juce::String(static_cast<int>(slicePoints.size()) - 1) + ".");
}

void MainComponent::exportSlices()
{
    {
        const juce::ScopedLock lock(audioBufferLock);
        if (slicePoints.size() < 2 || loadedAudio.getNumSamples() == 0)
        {
            setStatus("There are no slices to export.");
            return;
        }
    }

    auto chooser = std::make_shared<juce::FileChooser>(
        "Choose a folder for exported slices", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory));
    chooser->launchAsync(juce::FileBrowserComponent::openMode
                         | juce::FileBrowserComponent::canSelectDirectories,
        [this, chooser](const juce::FileChooser& result)
        {
            const auto folder = result.getResult();
            if (! folder.isDirectory())
                return;

            int exported = 0;
            juce::String error;
            {
                const juce::ScopedLock lock(audioBufferLock);
                auto* wavFormat = formatManager.findFormatForFileExtension("wav");
                if (wavFormat == nullptr)
                {
                    setStatus("WAV export format is unavailable.");
                    return;
                }

                for (std::size_t i = 0; i + 1 < slicePoints.size(); ++i)
                {
                    const auto start = slicePoints[i];
                    const auto length = slicePoints[i + 1] - start;
                    if (length <= 0)
                        continue;

                    const auto file = folder.getChildFile("H-FLOW_Slice_" + juce::String(static_cast<int>(i + 1)).paddedLeft('0', 3) + ".wav");
                    auto output = std::make_unique<juce::FileOutputStream>(file);
                    if (! output->openedOk())
                    {
                        error = "Could not create " + file.getFileName();
                        break;
                    }

                    // JUCE's legacy overload accepts a raw OutputStream pointer.
                    // The writer takes ownership of the stream only when creation succeeds.
                    auto* outputStream = output.get();
                    auto* writerRaw = wavFormat->createWriterFor(
                        outputStream, loadedSampleRate,
                        static_cast<unsigned int>(loadedAudio.getNumChannels()),
                        24, juce::StringPairArray{}, 0);

                    if (writerRaw == nullptr)
                    {
                        error = "Could not create WAV writer for " + file.getFileName();
                        break; // output still owns and closes the stream
                    }

                    output.release(); // ownership transferred to AudioFormatWriter
                    std::unique_ptr<juce::AudioFormatWriter> writer(writerRaw);

                    if (! writer->writeFromAudioSampleBuffer(loadedAudio, start, length))
                    {
                        error = "Failed to write " + file.getFileName();
                        break;
                    }
                    ++exported;
                }
            }

            if (error.isNotEmpty())
                setStatus(error + "  |  Exported " + juce::String(exported) + " files before the error.");
            else
                setStatus("Exported " + juce::String(exported) + " WAV slices to " + folder.getFullPathName());
        });
}
} // namespace hflow::app

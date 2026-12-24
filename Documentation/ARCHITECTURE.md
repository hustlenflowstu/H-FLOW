# H-FLOW Technical Architecture

## 1. Goals

H-FLOW is a beginner-first desktop DAW for Windows, macOS and Linux. The architecture prioritizes the Sound to Music workflow while keeping the audio engine modular enough to grow into a complete DAW.

## 2. High-level layers

```text
Presentation Layer (JUCE UI)
    Home / Studio / Sound to Music / Beat Maker / Mixer / Master / Export
                         |
Application Layer
    Commands / Project Session / Undo-Redo / User Preferences
                         |
Domain & Audio Core
    Audio Engine / Timeline / Clips / MIDI / Routing / Transport
                         |
Signature DSP Modules
    Sample Analysis / Transient Detection / Pitch Tracking
    Drum Slicing / Sample Mapping / 808 Synthesis / FX Processing
                         |
Mix & Delivery
    Track Processing / Auto Mix / Mastering / Offline Render
                         |
Platform Services
    Audio Devices / File System / MIDI Devices / OS Integration
```

## 3. Main modules

### App
Owns the application lifecycle and navigation. UI components issue commands; they do not own audio processing.

### Core
Portable data structures and deterministic algorithms. Must be testable without JUCE wherever practical.

### Audio
Owns audio-device configuration, transport, real-time processing graph, track routing, monitoring and recording. Audio callback code must avoid allocations, mutex waits and file operations.

### SoundToMusic
The signature feature. Planned pipeline:

1. Import or record audio.
2. Convert to analysis representation (mono analysis copy; preserve original stereo source).
3. Estimate duration, peak/RMS, transient positions and candidate pitch.
4. Let the user choose Drum, 808, Melody, FX, One-shot or Loop.
5. Apply the selected transformation with a preview.
6. Commit the result as a new clip or instrument; never overwrite the source.

Transformations should be staged:
- Drum: transient detection, slicing, fades, pad/sample mapping.
- 808: pitch estimation, root-note selection, playable sample mapping and/or synthesized sub-bass layer. Do not claim any arbitrary sound can become a clean 808 automatically.
- Melody: monophonic pitch tracking first; polyphonic transcription is a later, harder capability.
- FX: reverse, time stretch, pitch shift, filtering, envelope and modulation.
- Loop: tempo estimation and user-confirmed beat alignment.

### BeatMaker
Tempo-aware drum patterns, MIDI clips, piano roll and key-aware note suggestions. Generated patterns must remain editable.

### Mixer
Track gain/pan, inserts, sends, metering, automation and built-in effects. Processing should be modular and state-serializable.

### AutoMix
An analysis assistant, not a one-click promise of a perfect mix. It should:
- measure track loudness/peaks and frequency balance;
- identify likely masking and kick/bass conflicts;
- suggest starting levels, EQ and dynamics;
- explain each proposed change;
- provide A/B and undo.

### AutoMaster
A separate finalization stage that measures integrated loudness, true peak, clipping and dynamics, then proposes a mastering chain/profile. User can preview, adjust and bypass every step.

## 4. Audio thread safety

The real-time callback must not:
- allocate or free memory;
- open/read/write files;
- call UI methods;
- wait on mutexes or condition variables;
- perform unbounded work.

Use preallocated buffers, lock-free message queues or atomic parameter handoff. File decoding, analysis and rendering belong on worker threads.

## 5. Project model

A project should eventually serialize:
- project ID and schema version;
- sample rate and tempo;
- time signature and key (optional);
- tracks, clips and MIDI regions;
- source-media references and hashes;
- plugin/effect state;
- automation;
- routing and mixer state.

Use versioned project schemas and migrations. Autosave and crash recovery are release requirements, not optional polish.

## 6. Cross-platform strategy

Use JUCE for platform abstractions and CMake for build generation. Keep DSP independent of platform-specific UI. Test Windows, macOS and Linux separately; do not assume a successful Windows build proves cross-platform correctness.

## 7. Important architecture decisions

- Sound to Music is a first-class module, not buried inside the sampler.
- Preserve original audio and make transformations non-destructive.
- Start with robust transient slicing and monophonic pitch analysis; defer ambitious polyphonic AI transcription.
- Keep Auto Mix and Auto Master explainable and reversible.
- Delay embedding Tracktion Engine until licensing, project-model integration and technical fit have been reviewed.

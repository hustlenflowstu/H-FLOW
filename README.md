# H-FLOW

**Your Pocket Music Studio.**  
Record. Create. Transform. Mix. Master.

H-FLOW is a planned free, beginner-friendly, cross-platform digital audio workstation by **HF COMMUNITY**. Its defining feature is **Sound to Music**: importing or recording an everyday sound and turning it into musical material such as drums, pitched samples, 808-style bass sounds, melodies, and FX.

> Project status: early foundation / prototype. This repository is not yet a production-ready DAW.

## Product principles

- Beginner-first workflow; advanced controls stay out of the way until requested.
- Cross-platform desktop foundation: Windows, macOS, and Linux.
- Lightweight, responsive audio processing.
- Non-destructive editing and clear project recovery.
- Sound transformation is a core workflow, not an afterthought.
- Auto Mix and Auto Master must explain their changes and remain adjustable by the user.
- Free to use, with transparent open-source development.

## Planned feature areas

| Area | Planned capability |
|---|---|
| Recording | Audio input, monitoring, multi-track recording |
| Arrangement | Clips, trim/split, move, duplicate, time-stretch |
| Beat Maker | Drum sequencer, piano roll, tempo/key-aware patterns |
| Sound to Music | Transient slicing, pitch analysis, sample mapping, sound design |
| Mixer | Track gain, pan, EQ, compression, sends and effects |
| Auto Mix | Analysis-assisted level, EQ and dynamics suggestions |
| Auto Master | Loudness, true-peak and dynamics-aware mastering |
| Export | WAV/MP3 export, sample rate and bit depth |

## Current prototype

The first foundation includes:
- C++20 project structure and CMake build.
- JUCE desktop application shell (when the JUCE submodule is initialized).
- Basic audio-device callback / monitoring scaffold.
- WAV/AIFF sample import and basic sample analysis.
- Core sample analyzer tests that can run without JUCE.

**Not implemented yet:** actual drum/808/melody/FX conversion, full multitrack arrangement, MIDI sequencing, Auto Mix, Auto Master, and final export workflow. The interface must not be mistaken for completed functionality.

## Technology direction

- **C++20** for the audio core.
- **JUCE** for the cross-platform desktop shell, audio devices, file formats and UI.
- **CMake 3.22+** for builds.
- H-FLOW-owned DSP modules for Sound to Music, analysis, transformation, Auto Mix and Auto Master.

Tracktion Engine is intentionally not embedded in this first scaffold. It is a viable later option for DAW transport/arrangement infrastructure, but it has its own GPL/commercial terms and should only be adopted after the project license and distribution model are reviewed.

## Get the source

```bash
git clone --recurse-submodules https://github.com/HFCommunity/H-FLOW.git
cd H-FLOW
```

If you already cloned without submodules:

```bash
git submodule update --init --recursive
```

## Build the desktop app

Requirements:
- CMake 3.22 or newer
- A C++20 compiler
- Git
- Platform build tools:
  - Windows: Visual Studio 2022 with C++ desktop workload
  - macOS: Xcode command line tools
  - Linux: GCC/Clang plus the system development packages required by JUCE

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Run core tests without JUCE

This checks the portable sample-analysis module independently:

```bash
cmake -S . -B build-core -DHFLOW_BUILD_DESKTOP_APP=OFF -DHFLOW_BUILD_TESTS=ON
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```

## Repository layout

```text
H-FLOW/
├── Source/
│   ├── App/                  # JUCE desktop shell
│   ├── Core/                 # Portable DSP/data logic
│   ├── Audio/                # Audio engine (next implementation stage)
│   ├── SoundToMusic/         # Signature sound transformation system
│   ├── BeatMaker/            # Sequencer and MIDI generation
│   ├── Mixer/                # Mixer and built-in processing
│   ├── AutoMix/              # Analysis-assisted mixing
│   └── AutoMaster/           # Mastering analysis and processing
├── Tests/
├── Documentation/
└── external/JUCE/            # JUCE git submodule
```

## Development roadmap

1. **Foundation:** app shell, audio device setup, sample import, project model.
2. **Sound to Music:** transient detection, slicing, pitch tracking, sample mapping.
3. **Beat Maker:** tempo/key-aware MIDI generation and drum sequencing.
4. **DAW workflow:** multitrack recording, editing, transport, save/reopen.
5. **Mixing:** mixer, effects, automation and presets.
6. **Auto Mix / Auto Master:** explainable analysis and user-adjustable processing.
7. **Cross-platform release:** CI builds, testing, installers and documentation.

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). Please open an issue before starting large changes so the architecture remains consistent.

## Licensing

The repository is intended to be developed as a public open-source project. The exact top-level license and third-party distribution obligations must be confirmed before publishing binaries. JUCE's framework modules are dual-licensed under AGPLv3 or a commercial JUCE license; see the [JUCE license](https://github.com/juce-framework/JUCE/blob/master/LICENSE.md). Tracktion Engine has a separate GPL/commercial license.

Until the top-level license is finalized, do not assume that this scaffold grants permission to redistribute third-party dependencies or release proprietary binaries.

# Contributing to H-FLOW

Thank you for helping build H-FLOW.

## Before making changes
1. Open or comment on an issue describing the problem or proposal.
2. Keep changes focused and small.
3. Do not commit copyrighted samples, commercial presets, user recordings, API keys, or private project files.
4. Do not add a dependency without documenting its license and purpose.

## Engineering rules
- C++20.
- Keep real-time audio callback code allocation-free and lock-free where practical.
- Never perform disk I/O, UI work, network access, or blocking waits on the audio thread.
- Keep DSP and analysis code independent from UI components.
- Add tests for portable core algorithms.
- Prefer non-destructive operations and explicit user control.
- Avoid presenting heuristic analysis as guaranteed musical transcription.

## Pull requests
Include:
- What changed and why.
- Platforms/compiler tested.
- Steps to reproduce or test.
- Any CPU, latency, audio quality, or compatibility impact.

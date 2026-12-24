# Third-party dependencies

## JUCE
- Repository: https://github.com/juce-framework/JUCE
- Used for: desktop application framework, audio device abstraction, audio file formats, GUI.
- License: JUCE framework modules are dual-licensed under AGPLv3 or a commercial JUCE license.
- H-FLOW integrates JUCE as a Git submodule; JUCE source is not copied into this repository.
- Before distributing H-FLOW binaries, verify the exact JUCE version, modules used, and applicable license obligations.

## Tracktion Engine (not currently included)
- Repository: https://github.com/Tracktion/tracktion_engine
- Potential use: future DAW session/arrangement/playback infrastructure.
- License: GPLv3-or-later / commercial.
- Not included in this initial scaffold. Revisit only after documenting license compatibility and architecture tradeoffs.

## Dependency policy
Every added dependency must have:
- upstream URL and pinned version/commit;
- license identifier and required notices;
- purpose and modules used;
- platform/build implications.

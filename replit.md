# Post Malone Vocal Chain Plugin

## Overview
A JUCE audio plugin featuring a Post Malone-inspired vocal chain with:
- **Auto-Tune**: Pitch correction simulation with harmonic enhancement
- **Reverb**: Room-style reverb with adjustable wet/dry mix
- **Formant**: Formant shifting control
- **Glide**: Pitch transition time control
- **AD-LIB**: One-shot effect trigger for vocal emphasis (glowing neon green button)
- **ROCKSTAR MODE**: 8 seconds of chaos - maxes Auto-Tune, sets deep formant, increases glide & reverb, and fires random ad-libs (glowing red button)
- **IT'S LIT (Travis Mode)**: 12 seconds of Travis Scott vibes - max Auto-Tune, high-pitched nasal formant, wavy glide, huge reverb, and triple ad-lib fire rate (glowing purple button)

## Project Structure
```
/
├── Source/
│   ├── PluginProcessor.h/cpp    - Audio processing logic with 4 parameters
│   └── PluginEditor.h/cpp       - GUI with PostMaloneLookAndFeel (dark + neon green)
├── JUCE/                        - JUCE framework (v7.0.12)
├── CMakeLists.txt               - Build configuration
├── run_plugin.sh                - Run script for standalone app
└── build/                       - Build output directory
```

## Building
```bash
# Configure (Debug mode recommended for development)
cmake -B build -DCMAKE_BUILD_TYPE=Debug

# Build
cmake --build build -j4
```

## Running
```bash
./run_plugin.sh
```

## Plugin Formats
- **Standalone**: Desktop application at `build/PostMaloneVocalChain_artefacts/Debug/Standalone/`
- **VST3**: Plugin bundle at `build/PostMaloneVocalChain_artefacts/Debug/VST3/`

## Visual Effects
- **Smoke Skull Background**: Animated breathing smoke skull that slowly pulses and drifts
- **Neon Glow Buttons**: Custom LookAndFeel with layered glow rendering for buttons
- **Dark Void Theme**: Black background with atmospheric smoke effects

## Technical Details
- Framework: JUCE 7.0.12
- C++ Standard: C++17
- Build System: CMake
- GUI: Custom LookAndFeel with neon green (#00ff88) on dark background (#0a0a0a)

## Parameters
| Parameter | Range | Default | Description |
|-----------|-------|---------|-------------|
| Auto-Tune | 0-1 | 0.5 | Pitch correction amount |
| Reverb | 0-1 | 0.3 | Reverb wet/dry mix |
| Formant | -12 to +12 | 0 | Formant shift in semitones |
| Glide | 0-500ms | 50 | Pitch glide time |

## Recent Changes
- December 12, 2025: Initial project setup with full GUI (4 knobs, AD-LIB button)

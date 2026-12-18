# MaxFrame Analyzer

A Geometry Dash Geode mod based on the MIT-licensed Frame Window Counter project by hyper-5.

## Features
- Real-time frame-window tracking and visual markers.
- HUD counters and customizable window labels.
- Configurable sound effects.
- Frame-action editor with import/export support for supported macro formats.
- Dual-player controls and frame timeline.
- Precision ($L^*$) calculation tools and settings.
- Per-level data persistence and autosaves.

## Compatibility
- Geometry Dash 2.2091 (Windows)
- Geode SDK 6.1.0+
- Requires the `geode.node-ids` dependency (Geode will prompt to install it).

## Install
1. Download the latest `MaxFrame-Analyzer-Windows` artifact from the repository's GitHub Actions run.
2. Put the `.geode` file in your Geometry Dash `geode/mods` folder.
3. Start Geometry Dash and enable the mod in Geode.

## Build
GitHub Actions builds the Windows `.geode` package automatically on pushes to `main`.

## Upstream attribution
The frame-window tracking, UI, file handling, audio, and precision-calculation implementation is adapted from:
https://github.com/hyper-5/frame-window-counter

The upstream MIT license and copyright notice are included in `LICENSE`.

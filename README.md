# MaxFrame Analyzer

A Windows Geode mod project targeting Geometry Dash **2.2091**.

## Current status

The repository now contains the Geode project skeleton, manifest, CMake configuration, and a GitHub Actions workflow intended to build a Windows `.geode` artifact.

**This is not yet the finished mod.** The pause-menu button, input recording, frame-window scan, playback visuals, sound, and level statistics still need implementation and testing in Geometry Dash.

## Build

The workflow is in [`.github/workflows/build.yml`](.github/workflows/build.yml). When GitHub Actions runs successfully, its `.geode` package will be available under the workflow run's **Artifacts** section.

## Planned features

- RECORDING / STARTING control in the pause menu.
- Timestamped press/release recording, including practice mode and Frame Stepper.
- Independent frame-window categories: 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, and 15 frames.
- Analysis playback with circle indicators, frame counter, and sound.
- Return to pause menu and show full run statistics.
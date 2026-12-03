# Robrun

Standalone C++20 Windows simulation dashboard for visual debugging prototypes.
The target label is `ROB RUN.exe`; the application does not connect to that
process. All preview entities are fictional. No game memory access, gameplay
automation, injection, or anti-cheat bypass is implemented.

## Tabs

- Dashboard: reference offsets and build metadata labels.
- Combat: crosshair, adjustable preview circle, and a fixed sample marker.
- Players: simulated boxes, skeletons, health bars, names, distances, snaplines.
- World: fictional loot, vehicle, and object markers.
- Radar: fictional player and world-object dots.
- Settings: preview color picker and local profile save/load.

Profiles are stored in the Windows temporary directory as `Robrun-preview.ini`.
No global hotkeys or game overlays are installed.

## Requirements

- CMake 3.20+
- Visual Studio 2022 and Windows SDK

## Build

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\robrun.exe
```

The Windows executable opens a native Win32 dashboard. On other platforms,
the console scaffold remains available without the GUI.

## Project layout

- `include/robrun/`: headers and supplied offset reference definitions.
- `src/`: application and GUI source.
- `config/`: existing console configuration.

The supplied offsets have not been independently validated. They are displayed
as reference information and are not used to access a game process.

# Robrun

A standalone C++20 Windows offset-reference dashboard. The Windows application
shows build metadata, selected object-field offsets, and function RVAs in a
read-only table. It does not read or modify another process's memory, inject
code, automate gameplay, or bypass anti-cheat systems.

## Requirements

- CMake 3.20+
- Visual Studio 2022 (Windows) or a C++20 compiler (non-Windows scaffold)

## Build on Windows

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\robrun.exe
```

On Windows, Robrun opens a native Win32 dashboard with a searchable-by-eye
reference table. The dashboard currently displays representative entries from
the complete offset definitions in `include/robrun/offsets.hpp`.

## Project layout

- `include/robrun/` — public headers and structured offset definitions
- `src/` — application and GUI source
- `config/` — local application configuration

## Offset conventions

- Field offsets are relative to their owning object.
- RVAs are relative to the owning module's loaded base address.
- `GameObjectManager` is listed relative to `UnityPlayer.dll`.

The offsets are user-supplied reference data and have not been runtime-validated
by this project. Confirm the target build before relying on them.

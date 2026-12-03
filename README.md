# Robrun

A small, standalone C++20 application scaffold for learning and experimenting with
Windows/C++ tooling. This repository intentionally contains no game injection,
memory manipulation, anti-cheat bypass, or gameplay automation.

## Requirements

- CMake 3.20+
- A C++20 compiler (Visual Studio 2022, GCC, or Clang)

## Build

### Windows (Visual Studio)

```powershell
cmake -S . -B build
cmake --build build --config Release
.`buildReleaseobrun.exe
```

### Linux / macOS

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/robrun
```

## Project layout

- `include/robrun/` — public headers
- `src/` — application source
- `config/` — local application configuration

## Configuration

Edit `config/robrun.ini`:

```ini
app_name=Robrun
debug_mode=true
```

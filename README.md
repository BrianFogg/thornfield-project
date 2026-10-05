# Thornfield

A fantasy farming village project for learning C++, game development, AI, simulation, and robotics.

## Mission 0 baseline

The project is split into two layers:

- `thornfield_core` — simulation/world code with no SDL dependency.
- `thornfield` — the SDL application that displays and interacts with the simulation.

`Farm` is the first world object in the simulation core. Mission 1 will turn it into the village tile grid.

## Tech stack

- C++20
- SDL3
- SDL3_ttf (available for upcoming UI/text work)
- CMake
- vcpkg manifest mode

## Build instructions

### Windows

1. Configure: `cmake --preset windows-debug`
2. Build: `cmake --build --preset windows-debug`
3. Run: `.\build\windows\Debug\thornfield.exe`

### macOS

1. Configure: `cmake --preset mac-debug`
2. Build: `cmake --build --preset mac-debug`
3. Run: `./build/mac/thornfield`

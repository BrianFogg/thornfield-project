# Thornfield

**Thornfield** is a fantasy farming simulation this project starts as a small tile-based farm where a peasant can move around the world, till soil, plant wheat, watch crops grow through multiple stages, harvest them, and manage inventory as days and seasons pass.

In the future, I would like to expand thornfield into a larger configurable world with multiple AI-controlled peasants, pathfinding, economic systems, markets, and reinforcement-learning agents that can learn how to farm, sell resources, and develop strategies for maximizing profit over time.

**Built by me, with an AI LLM used as a mentor for code review, asset creation, planning discussions and occasional code examples and debugging not as a substitute for my own design decisions, implementations, and understanding of the code.**

## Why I’m Building Thornfield

Thornfield is a personal learning project designed to combine several areas I want to become stronger in: modern C++, Rust, Python, game architecture, simulation design, pathfinding, artificial intelligence, reinforcement learning, and eventually robotics.

Another major reason for building Thornfield is to use it as a visual simulation environment for developing and experimenting with AI agents.

This game provides a controlled world where an agent can observe state, make decisions, take actions, and receive measurable outcomes. That makes it a useful environment for exploring pathfinding, decision-making, reinforcement learning, multi-agent behavior, and economic strategy.

## Thornfield Simulation

### Tech stack

| Technology | Purpose |
|---|---|
| **C++20** | Core game and simulation logic |
| **SDL3** | Windowing, input, and rendering |
| **SDL3_ttf** | Text and font rendering |
| **SDL3_image** | PNG/image loading |
| **CMake** | Build configuration |
| **vcpkg (manifest mode)** | Dependency management |

The project is split into two layers:

- `thornfield_core` — simulation/world code with no SDL dependency.
- `thornfield` — the SDL application that displays and interacts with the simulation.


### Current Screenshot
![Thornfield current screen](docs/images/thornfield_simulation_current_screenshot.png)

## Map Configuration

Thornfield maps use single-character symbols to define terrain, objects, and spawn locations.

| Symbol | Meaning |
|---|---|
| `G` | Grass |
| `S` | Soil |
| `W` | Water |
| `R` | Rock / Stone |
| `P` | Peasant spawn |
| `T` | Tree on Grass |

## Controls

| Key | Action |
|---|---|
| `← ↑ ↓ →` | Move |
| `T` | Till soil |
| `P` | Plant wheat |
| `H` | Harvest |

### Build instructions

Navigate to the folder **thornfield**, inside of terminal before running below commands.

#### Windows

1. Configure: `cmake --preset windows-debug`
2. Build: `cmake --build --preset windows-debug`
3. Run: `.\build\windows\Debug\thornfield.exe`

#### macOS

1. Configure: `cmake --preset mac-debug`
2. Build: `cmake --build --preset mac-debug`
3. Run: `./build/mac/thornfield`


## Thornfield Observer

### Tech stack

| Technology | Purpose |
|---|---|
| **Rust** | Core application logic and desktop tooling |
| **egui / eframe** | Native desktop UI and dashboard rendering |
| **Serde** | Serialization and deserialization of telemetry data |
| **serde_json** | JSON encoding/decoding for mock data and future telemetry messages |

### Current Screenshot
![Thornfield current screen](docs/images/thornfield_observer_current_screenshot.png)

### Build instructions

Navigate to the folder **thornfield-observer**, inside of terminal before running below commands.

#### Windows / macOS

1. `Cargo Build`
2. `Cargo Run`

## Thornfield AI

### Tech stack
| Technology | Purpose |
|---|---|
| **Python** | Core AI Logic|
- Python
# Thornfield

**Thornfield** is a fantasy farming simulation. This project starts as a small tile-based farm where a peasant can move around the world, till soil, plant crops, watch crops grow through multiple stages, harvest them, and manage inventory as days and seasons pass.

In the future, I would like to expand Thornfield into a larger configurable world with multiple AI-controlled peasants, pathfinding, economic systems, markets, and reinforcement-learning agents that can learn how to farm, sell resources, and develop strategies for maximizing profit over time.

**Built by me, with an AI LLM used as a mentor for code review, asset and test case creation, planning discussions, occasional code examples, and debugging—not as a substitute for my own design decisions, implementations, and understanding of the code.**

## Why I’m Building Thornfield

Thornfield is a personal learning project designed to combine several areas I want to become stronger in: modern C++, Rust, Python, game architecture, simulation design, pathfinding, artificial intelligence, reinforcement learning, and eventually robotics.

Another major reason for building Thornfield is to use it as a visual simulation environment for developing and experimenting with AI agents.

## Helper Scripts

Thornfield includes helper scripts for Windows and macOS so the C++ simulation, Rust Observer, and Python AI components can be configured, built, and launched consistently.

| Task | Windows | macOS |
|---|---|---|
| Configure CMake | `.\scripts\windows\configure-debug.ps1` | `./scripts/mac/configure-debug.sh` |
| Build C++ Debug | `.\scripts\windows\build-debug.ps1` | `./scripts/mac/build-debug.sh` |
| Run Thornfield game/simulator | `.\scripts\windows\run-game.ps1` | `./scripts/mac/run-game.sh` |
| Run Rust Observer | `.\scripts\windows\run-observer.ps1` | `./scripts/mac/run-observer.sh` |
| Run Python AI | `.\scripts\windows\run-ai.ps1` | `./scripts/mac/run-ai.sh` |
| Run full stack | `.\scripts\windows\run-all.ps1` | `./scripts/mac/run-all.sh` |
| Run full stack - Console Hidden | `.\scripts\windows\run-all-hidden.ps1` | `./scripts/mac/run-all-hidden.sh` |

### Direct CMake Commands

| Task | Windows | macOS |
|---|---|---|
| Configure | `cmake --preset windows-debug` | `cmake --preset mac-debug` |
| Build | `cmake --build --preset windows-debug` | `cmake --build --preset mac-debug` |

## Thornfield Simulation

### Tech stack

| Technology | Purpose |
|---|---|
| **C++20** | Core game and simulation logic |
| **SDL3** | Windowing, input, and rendering |
| **SDL3_ttf** | Text and font rendering |
| **SDL3_image** | PNG/image loading |
| **nlohmann-json** | JSON serialization and parsing |
| **pybind11** | Python bindings for the C++ simulation |
| **CMake** | Build configuration |
| **vcpkg (manifest mode)** | Dependency management |

The C++ project is split into several components:

- `thornfield_core` — simulation/world code with no SDL dependency.
- `thornfield` — the SDL application that displays and interacts with the simulation.
- `thornfield_telemetry` — publishes simulation telemetry to external tools.
- `thornfield_control` — receives external agent actions and control requests.
- `thornfield_cpp` — pybind11 module that exposes the headless C++ environment to Python.

### Current Screenshot

![Thornfield current screen](docs/images/thornfield_simulation_current_screenshot.png)

## Map Configuration

Thornfield maps use single-character symbols to define terrain, objects, and spawn locations.

| Symbol | Meaning |
|---|---|
| `G` | Grass |
| `S` | Soil |
| `W` | Water |
| `R` | Stone terrain |
| `D` | Path |
| `P` | Peasant spawn on Grass |
| `T` | Tree on Grass |
| `F` | Fence on Grass |
| `H` | House on Grass |
| `B` | Bridge on Water |
| `L` | Flower on Grass |
| `N` | Sign on Grass |
| `O` | Rock object on Grass |

## Controls

| Key | Action |
|---|---|
| `← ↑ ↓ →` | Move |
| `T` | Till soil |
| `P` | Plant wheat |
| `H` | Harvest |
| `F1` | Debug Mode |
| `Left Click` | Run A* |

## Thornfield Observer

### Tech stack

| Technology | Purpose |
|---|---|
| **Rust** | Core application logic and desktop tooling |
| **egui / eframe** | Native desktop UI and dashboard rendering |
| **Serde** | Serialization and deserialization of telemetry data |
| **Serde_json** | JSON encoding/decoding for telemetry messages |
| **Tokio** | Asynchronous networking |

### Current Screenshot

![Thornfield current screen](docs/images/thornfield_observer_current_screenshot.png)

### Telemetry Protocol

#### Snapshot
- **Name:** thornfield-telemetry
- **Version:** 1
- **Transport:** localhost TCP
- **Port:** 7878
- **Encoding:** UTF-8
- **Format:** JSON
- **Framing:** One compact JSON message per line, ending with `\n`
- **Message type:** snapshot

#### Map 
- **Name:** thornfield-telemetry
- **Version:** 2
- **Transport:** localhost TCP
- **Port:** 7878
- **Encoding:** UTF-8
- **Format:** JSON
- **Framing:** One compact JSON message per line, ending with `\n`
- **Message type:** map

## Thornfield AI

### Tech stack

| Technology | Purpose |
|---|---|
| **Python** | Core AI logic, training loops, rewards, and agents |
| **pybind11** | Direct access to the headless C++ simulation |
| **TCP / JSON** | External control of the visible C++ simulator |

The Python AI can currently run in two modes:

- **Headless** — Python communicates directly with the C++ environment through `thornfield_cpp` for faster training.
- **Visible** — Python communicates with the running Thornfield simulator through the control protocol so agent actions can be watched in real time.

The current AI implementation includes a simple bandit agent used to experiment with action selection, rewards, and communication between Python and the C++ simulation.

### Current Screenshot

![Thornfield AI current screen](docs/images/thornfield_ai_current_screenshot.png)

## Cheat Sheet
📄 **[View the Cheat Sheet Here](thornfield-ai/Thornfield_AI_CheatSheet.md)**


## Control Protocol

| Setting | Value |
|---|---|
| Version | `1` |
| Transport | TCP |
| Address | `127.0.0.1` |
| Port | `7879` |
| Encoding | UTF-8 |
| Format | JSON |
| Framing | NDJSON |
| Server | Thornfield C++ simulator |
| Client | Python AI or other external controller |

The control protocol is separate from the telemetry protocol. Telemetry uses port `7878` for observing the simulation, while control uses port `7879` for sending requests and agent actions to the visible simulator.

Current control request types include:

- `observe` — requests the current agent observation.
- `step` — applies an agent action and returns the result.
- `reset` — reserved for resetting the simulation state.


## NeuroVis

### Description

NeuroVis is my personal neural network framework, developed separately in Rust. Thornfield includes the compiled NeuroVis executable and trained ThornMind models for use by its Python AI system.

The Python AI communicates with NeuroVis through JSON messages over standard input and output, allowing neural network predictions to be performed independently of the simulation.

The full NeuroVis source code and development environment are maintained in a separate project.
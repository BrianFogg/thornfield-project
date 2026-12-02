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

The Python AI system supports bandit, reactive, and external agents. External agents communicate over TCP using JSON messages, allowing independently developed AI frameworks such as NeuroVis to interact with Thornfield.

Both headless and visible modes support movement, waiting, tilling, planting wheat, corn, carrots, and potatoes, and harvesting.

The AI interface provides normalized observations containing nearby terrain, crops, growth stages, world objects, inventory, and game state. Action results include success information, and the reward system supports terrain-aware movement and farming-specific rewards.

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

### AI Actions and Rewards

Thornfield's external-agent interface recognizes the following actions:

| Action | Description |
|---|---|
| `Up`, `Down`, `Left`, `Right` | Move the peasant |
| `Wait` | Advance without performing a farming action |
| `Till` | Prepare the current tile for planting |
| `PlantWheat`, `PlantCorn`, `PlantCarrot`, `PlantPotato` | Plant the selected crop |
| `Harvest` | Harvest a mature crop |

The initial reward system uses these values:

| Outcome | Reward |
|---|---:|
| Successful movement onto a path | +2.0 |
| Successful movement onto other walkable terrain | +1.0 |
| Successful tilling | +3.0 |
| Successful planting | +4.0 |
| Successful harvesting | +10.0 |
| Waiting successfully | 0.0 |
| Failed action | -1.0 |

These values are provisional and will be adjusted as ThornMind's farming behavior is evaluated.

The simulation reports action success independently from reward, allowing agents to distinguish successful farming actions from unsuccessful attempts.

## NeuroVis

### Description

NeuroVis is my independently developed neural network and reinforcement-learning framework, written in Rust.

Thornfield acts as a simulation environment for training and evaluating AI agents developed using NeuroVis. The two projects remain independent and communicate through a TCP/JSON interface.

Thornfield's Python external-agent server listens for connections from NeuroVis and exchanges observations, selected actions, rewards, action outcomes, and episode-completion information.

The external-agent interface uses port `8765` by default, independently of Thornfield's C++ control protocol on port `7879` and telemetry protocol on port `7878`.

The current ThornMind navigation model supports four movement actions. Support for the expanded farming action set is being developed in NeuroVis.

The full NeuroVis source code and development environment are maintained in a separate project.
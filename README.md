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
| Run Game + AI | `.\scripts\windows\run-game_and_ai.ps1` | `./scripts/mac/run-game_and_ai.sh` |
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

The Python AI system supports bandit, reactive, and external agents. External agents communicate over TCP using JSON messages, allowing independently developed AI frameworks such as [NeuroVis](https://github.com/BrianFogg/neurovis) to interact with Thornfield.

Both headless and visible modes support movement, waiting, tilling, planting wheat, corn, carrots, and potatoes, and harvesting.

The AI interface provides normalized observations containing nearby terrain, crops, growth stages, world objects, inventory, and game state. Action results include success information, and the reward system supports terrain-aware movement and farming-specific rewards.

### Current Screenshot

![Thornfield AI current screen](docs/images/thornfield_ai_current_screenshot.png)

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
| Successful movement onto a path | 0.0 |
| Successful movement onto other walkable terrain | 0.0 |
| Successful tilling | +3.0 |
| Successful planting | +4.0 |
| Successful harvesting | +10.0 |
| Waiting successfully | 0.0 |
| Failed action | -1.0 |

These values are provisional and will be adjusted as agents (such as ThornMind, a model trained with [NeuroVis](https://github.com/BrianFogg/neurovis)) are evaluated.

The simulation reports action success independently from reward, allowing agents to distinguish successful farming actions from unsuccessful attempts.

## External AI Connectivity

Thornfield supports external AI agents through a TCP/JSON interface. This allows independently developed AI frameworks and applications to interact with the simulation without depending on Thornfield's internal implementation.

The Python external-agent server acts as a bridge between an external AI client and Thornfield's C++ simulation.

### Connection Settings

| Setting | Value |
|---|---|
| Transport | TCP |
| Address | `127.0.0.1` |
| Default port | `8765` |
| Encoding | UTF-8 |
| Message format | JSON |
| Framing | NDJSON (one JSON message per line) |
| Server | Thornfield Python external agent |
| Client | External AI application |

These settings are configurable in `thornfield-ai/configs/ai.json`.

### Connecting an External AI

1. Configure `thornfield-ai/configs/ai.json`:

   ```json
   {
     "run_mode": "visible",
     "agent_type": "external",
     "steps": 100,
     "visible_step_delay": 0.35,
     "observation_radius": 1,
     "external_agent": {
       "host": "127.0.0.1",
       "port": 8765
     }
   }
   ```

2. Start Thornfield using the appropriate platform script:

   **Windows**
   ```powershell
   .\scripts\windows\run-all.ps1
   ```

   **macOS**
   ```bash
   ./scripts/mac/run-all.sh
   ```

3. Connect an external AI client to the configured TCP address and port.

4. Exchange newline-delimited JSON messages using the protocol below.

### External AI Message Protocol

**1. Observation — Thornfield → AI**

Thornfield sends the current game state:

```json
{
  "type": "observation",
  "observation": {
    "world_width": 20,
    "world_height": 20,
    "day": 1,
    "current_season": "Spring",
    "agent": {
      "grid_x": 5,
      "grid_y": 5,
      "direction": "Down",
      "inventory": {}
    },
    "tiles": []
  }
}
```

The example is abbreviated. Actual observations include nearby tiles and their terrain, crop, growth-stage, and object information. World dimensions and coordinates depend on the loaded map.

**2. Action — AI → Thornfield**

The external AI selects an action:

```json
{
  "type": "action",
  "action": "PlantWheat"
}
```

Supported actions are documented in the *AI Actions and Rewards* section.

**3. Transition — Thornfield → AI**

After executing the action, Thornfield returns a transition with the reward, the next observation, whether the episode has ended, and whether the action succeeded:

```json
{
  "type": "transition",
  "action": "PlantWheat",
  "reward": 4.0,
  "observation": { "...": "next observation, same shape as above" },
  "done": false,
  "action_succeeded": true
}
```

**4. Repeat**

Thornfield sends the next observation, and the loop continues until the configured number of steps is reached or the episode ends. An external agent can store each observation, action, reward and next observation as an experience for training.

## Credits

- **Code:** Brian Fogg, supported by AI.
- **Art:** Sprites and tiles were created with ChatGPT image generation.
- **Font:** [Pixelify Sans](https://fonts.google.com/specimen/Pixelify+Sans), licensed under the SIL Open Font License 1.1 (see `thornfield/assets/fonts/OFL.txt`).
- **Libraries:** SDL3, SDL3_ttf, SDL3_image, nlohmann-json, pybind11, egui/eframe, Serde, Tokio, each under its own license.

## License

Thornfield's code and art are released under the [MIT License](LICENSE). The Pixelify Sans font keeps its own SIL Open Font License.

## Author

**Brian Fogg**

GitHub: https://github.com/BrianFogg
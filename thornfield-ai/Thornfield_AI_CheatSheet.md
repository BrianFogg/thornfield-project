# Thornfield Python Developer Cheat Sheet

> Python-facing interaction reference only.  
> Scope: how Python code observes Thornfield, creates actions, steps the C++ simulation, and controls the visible game.

---

## 1. Mental model

Thornfield has two Python interaction paths:

```text
HEADLESS / TRAINING
Python
  |
  | pybind11
  v
thornfield_cpp
  |
  v
thornfield_core
```

```text
VISIBLE GAME CONTROL
Python
  |
  | TCP / NDJSON
  | 127.0.0.1:7879
  v
thornfield_control
  |
  v
running SDL game
```

Core rule:

```text
Python decides.
C++ validates and runs the world.
Rust observes.
```

Python should **request actions**, not duplicate C++ world rules.

---

## 2. Python package layout

Current AI-side structure:

```text
thornfield-ai/
├── main.py
├── actions/
│   ├── __init__.py
│   ├── movement.py
│   └── action_executor.py
├── agents/
│   ├── __init__.py
│   ├── bandit_agent.py
│   └── reactive_agent.py
├── control/
│   ├── __init__.py
│   └── client.py
├── observations/
│   ├── __init__.py
│   └── observation_adapter.py
├── training/
│   ├── __init__.py
│   └── rewards.py
└── utils/
```

Responsibilities:

| Module | Responsibility |
|---|---|
| `main.py` | Runs the agent loop and selects headless vs visible execution. |
| `agents/*` | Decides which action to take. |
| `actions/movement.py` | Converts movement choices into C++ `AgentAction` objects. |
| `actions/action_executor.py` | Routes a chosen action to either pybind headless execution or TCP visible execution. |
| `observations/observation_adapter.py` | Normalizes headless pybind observations and visible JSON observations into one Python-facing shape. |
| `control/client.py` | TCP client for controlling the running visible game. |
| `training/rewards.py` | Reward calculations / learning-side reward helpers. |

---

## 3. C++ action contract exposed to Python

### `AgentActionType`

Current action enum:

```cpp
enum class AgentActionType {
    Wait,
    Move,
    Till,
    Plant,
    Harvest
};
```

Python usage is through `thornfield_cpp.AgentActionType`:

```python
thornfield_cpp.AgentActionType.Wait
thornfield_cpp.AgentActionType.Move
thornfield_cpp.AgentActionType.Till
thornfield_cpp.AgentActionType.Plant
thornfield_cpp.AgentActionType.Harvest
```

### `AgentAction`

C++ struct:

```cpp
struct AgentAction {
    AgentActionType type = AgentActionType::Wait;
    int dx = 0;
    int dy = 0;
    std::optional<CropType> crop_type;
};
```

Python creates this through:

```python
action = thornfield_cpp.AgentAction()
```

| Field | Meaning |
|---|---|
| `type` | Action kind. |
| `dx` | Horizontal movement delta for `Move`. |
| `dy` | Vertical movement delta for `Move`. |
| `crop_type` | Crop to plant for `Plant`. Not required for other actions. |

---

## 4. Action semantics

### Wait

```text
type = Wait
dx = 0
dy = 0
crop_type = none
```

Expected result: successful no-op.

```python
action = thornfield_cpp.AgentAction()
action.type = thornfield_cpp.AgentActionType.Wait
result = env.step(action)
```

### Move

Movement is **cardinal only**.

```text
Up     dx= 0, dy=-1
Down   dx= 0, dy= 1
Left   dx=-1, dy= 0
Right  dx= 1, dy= 0
```

Do not send diagonal, multi-tile, or zero-delta `Move` actions.

C++ owns walkability/collision validation. A move can fail if the target is out of bounds, blocked, non-walkable, or otherwise invalid.

### Till

```text
type = Till
```

Applies to the agent's current tile. C++ decides whether the tile can be tilled.

### Plant

```text
type = Plant
crop_type = required
```

Current AI code uses wheat:

```python
action.crop_type = thornfield_cpp.CropType.Wheat
```

C++ validates planting legality.

### Harvest

```text
type = Harvest
```

Applies to the current tile. C++ validates crop presence and harvest readiness.

---

## 5. Movement helper

Current Python movement code maps high-level choices into C++ actions.

Conceptually:

```python
movement_actions = {
    "Up":    (0, -1),
    "Down":  (0,  1),
    "Left":  (-1, 0),
    "Right": (1,  0),
}
```

Use:

```python
from actions.movement import move_peasant

action = move_peasant("Left")
```

`move_peasant()` returns a `thornfield_cpp.AgentAction`.

Agents normally choose one of:

```text
"Up"
"Down"
"Left"
"Right"
"Wait"
```

and leave C++ action construction to the action layer.

---

## 6. Unified action executor

Current executor:

```python
import thornfield_cpp

from actions.movement import move_peasant


def execute_headless_action(env, choice):
    if choice == "Wait":
        action = thornfield_cpp.AgentAction()
        action.type = thornfield_cpp.AgentActionType.Wait

        return env.step(action)

    action = move_peasant(choice)
    return env.step(action)


def execute_visible_action(client, choice):
    if choice == "Wait":
        return client.step("Wait")

    return client.move(choice)
```

Architecture:

```text
Agent chooses intent
        |
        v
action_executor.py
   /             \
pybind           TCP
headless         visible
```

An agent should not need to know which transport is active.

---

## 7. Headless interaction: `thornfield_cpp`

### Purpose

`thornfield_cpp` is the pybind11 extension exposing the C++ simulation core to Python. It links to `thornfield_core`, not SDL rendering.

Use it for training, fast simulation, automated tests, and agent development without opening the game window.

### Import

```python
import thornfield_cpp
```

The provided AI launcher configures `PYTHONPATH` so Python can find the built extension. `THORNFIELD_ROOT` is also set to the monorepo root by the launcher.

### `Environment`

The headless boundary is the C++ `Environment` exposed through `thornfield_cpp`.

Primary interaction pattern:

```python
observation = env.observe()
result = env.step(action)
```

The exact current constructor parameters for `thornfield_cpp.Environment` are binding-defined. Use the checked-out binding and current `thornfield-ai/main.py` as the source of truth rather than hardcoding an older signature.

Useful verification:

```python
import thornfield_cpp

help(thornfield_cpp.Environment)
print(thornfield_cpp.Environment.__doc__)
```

### `Environment.observe()`

Returns the current C++ agent observation without taking an action.

Preferred usage:

```python
raw_observation = env.observe()
observation = normalize_observation(raw_observation)
```

### `Environment.step(action)`

Input:

```text
thornfield_cpp.AgentAction
```

C++ validates and applies the action, then returns the current bound step result/observation.

```python
action = move_peasant("Right")
result = env.step(action)
```

### Current headless limitation

**`Environment.step()` does not currently advance game time.**

Repeated headless steps therefore do not, by themselves, mature crops. Do not assume one action equals one game-time tick/day until explicit time semantics are added.

---

## 8. Observation contract

Both transports ultimately rely on the C++ observation builder:

```text
BuildAgentObservation(...)
```

The visible game currently builds observations using the farm, peasant, game time, and agent id `1`.

Python deliberately normalizes both representations through:

```text
thornfield-ai/observations/observation_adapter.py
```

Agent code should consume the **normalized observation**, not branch on transport.

```python
raw = ...
observation = normalize_observation(raw)
choice = agent.choose_action(observation)
```

Why the adapter exists:

```text
headless -> pybind C++ object
visible  -> decoded JSON dict
             |
             v
      normalized Python dict
```

### Exact field names

The exact `AgentObservation` member list is binding-defined and may evolve. The source-of-truth pair is:

```text
C++ AgentObservation / pybind binding
thornfield-ai/observations/observation_adapter.py
```

Do **not** bypass `observation_adapter.py` in ordinary agent code unless you are intentionally working at the transport boundary.

---

## 9. Agent interface

Current agents follow this conceptual interface:

```python
class Agent:
    def choose_action(self, observation=None):
        ...

    def update(self, ...):
        ...
```

### `ReactiveAgent`

Current behavior:

- consumes the normalized observation;
- considers walkable cardinal neighbors;
- chooses a legal movement direction;
- falls back to `"Wait"` when no movement is available;
- learning update is a no-op.

### `BanditAgent`

Current behavior:

- `choose_action(observation=None)`;
- epsilon exploration;
- maintains action-value estimates;
- stateless with respect to world position/state;
- updates estimates from reward.

World rules remain in C++; learning policy remains in Python.

---

## 10. Visible-game control

### Transport

```text
Host: 127.0.0.1
Port: 7879
Transport: TCP
Framing: newline-delimited JSON (NDJSON)
Protocol version: 1
```

Python connects through:

```text
thornfield-ai/control/client.py
```

Use the client abstraction instead of opening raw sockets in agent code.

### Supported request types

Current visible control implementation supports:

```text
Observe
Step
```

`Reset` is reserved for future work but is **not implemented**.

Unsupported requests return an error equivalent to:

```text
Request type not implemented
```

### Observe

Conceptual Python call:

```python
observation = client.observe()
```

Observe does not apply an action.

### Step

Conceptual Python call:

```python
result = client.step(...)
```

Movement normally uses:

```python
result = client.move("Left")
```

Server behavior:

1. receives the requested action;
2. cancels active click-to-path/pathfinding movement state;
3. applies the same C++ action rules used by the game;
4. records whether the action succeeded;
5. builds a fresh observation;
6. returns the result to Python.

Visible step result semantics:

```text
type = StepResult
action_succeeded = bool
observation = fresh AgentObservation
```

Do not infer success merely because the server responded. Check `action_succeeded`.

---

## 11. Request IDs and protocol version

Visible control responses preserve the request id:

```text
response.id = request.id
```

Current protocol version:

```text
1
```

Use request IDs to correlate requests/responses if the client becomes concurrent later.

Do not assume TCP packet boundaries equal message boundaries. NDJSON framing means each JSON object ends with `\n`.

---

## 12. Visible vs headless equivalence

Design goal:

```text
same action meaning
same C++ rules
same observation meaning
different transport
```

Headless:

```python
result = execute_headless_action(env, choice)
```

Visible:

```python
result = execute_visible_action(client, choice)
```

Bad agent design:

```python
class MyAgent:
    def choose_action(self, observation):
        client.move("Left")
```

Preferred:

```python
class MyAgent:
    def choose_action(self, observation):
        return "Left"
```

The runner/executor performs the action.

---

## 13. C++ is authoritative

Python should **not** reimplement these as authoritative rules:

```text
map bounds
walkability
collision
world-object blocking
tilling legality
planting legality
harvest legality
crop transitions
movement validation
```

Python may use observations to predict legality, but C++ is the final validator.

An invalid action is a normal environment outcome, not necessarily a Python error.

---

## 14. Current world interaction vocabulary

### Terrain

Current terrain includes:

```text
Grass
Soil
Water
Stone
Path
```

Important current behavior:

```text
Grass -> walkable
Soil  -> walkable, higher movement cost
Path  -> walkable
Water -> blocked unless crossed by a Bridge
Stone -> blocked
```

### World objects

Current object types:

```text
Tree
Fence
House
Bridge
Flower
Sign
Rock
```

Agent-facing movement behavior:

```text
Tree   -> blocks
Fence  -> blocks
House  -> blocks
Bridge -> allows crossing water
Flower -> terrain determines walkability
Sign   -> blocks
Rock   -> blocks
```

The farmhouse has a multi-tile C++ footprint, so Python must query/obey C++ walkability rather than assuming one map symbol means one blocked cell.

---

## 15. Movement cost

Current important costs:

```text
Bridge -> 1
Grass  -> 1
Path   -> 1
Soil   -> 2
blocked/non-walkable -> not traversable
```

At present, `Path` and `Grass` have the same movement cost.

---

## 16. Crop vocabulary

Current crop used by Python:

```text
Wheat
```

Plant action:

```python
action.type = thornfield_cpp.AgentActionType.Plant
action.crop_type = thornfield_cpp.CropType.Wheat
```

Crop growth and action legality are C++ simulation concerns.

---

## 17. Typical headless loop

```python
import thornfield_cpp

from actions.action_executor import execute_headless_action
from observations.observation_adapter import normalize_observation

# Construct using the current binding/main.py contract.
env = ...

while True:
    raw_observation = env.observe()
    observation = normalize_observation(raw_observation)

    choice = agent.choose_action(observation)
    result = execute_headless_action(env, choice)

    # reward = ...
    # agent.update(...)
```

Remember: `env.step()` currently does not advance game time.

---

## 18. Typical visible-game loop

The SDL game must already be running and listening on `7879`.

```python
from actions.action_executor import execute_visible_action
from control.client import ControlClient
from observations.observation_adapter import normalize_observation

client = ControlClient(...)

while True:
    raw_observation = client.observe()
    observation = normalize_observation(raw_observation)

    choice = agent.choose_action(observation)
    result = execute_visible_action(client, choice)

    # optional reward/update logic
```

Use the current constructor/connection methods defined in `control/client.py`; do not duplicate socket logic in agents.

---

## 19. Launcher behavior

Preferred launchers configure the Python/C++ boundary.

Windows:

```text
scripts/windows/run-ai.ps1
scripts/windows/run-all.ps1
scripts/windows/run-all-hidden.ps1
```

macOS:

```text
scripts/mac/run-ai.sh
scripts/mac/run-all.sh
scripts/mac/run-all-hidden.sh
```

The AI launcher configures:

```text
PYTHONPATH
    -> directory containing the built thornfield_cpp extension

THORNFIELD_ROOT
    -> thornfield-project monorepo root
```

Use the launchers during normal development instead of copying the extension into the Python package.

---

## 20. Ports: control vs telemetry

```text
7879 = CONTROL
       Python -> running game
       Observe / Step

7878 = TELEMETRY
       C++ -> Rust Observer
       snapshots / monitoring
```

Python agent code uses `7879` for visible control.

Do not send control commands to `7878`.

---

## 21. Failure handling

Actions are requests and are not guaranteed to succeed.

Normal failures include:

```text
Move into fence/tree/house/rock/sign
Move into water without bridge
Move outside map
Till invalid tile
Plant invalid tile
Harvest invalid/unready crop
```

Visible control explicitly reports:

```text
action_succeeded
```

Treat failure as environment feedback.

---

## 22. Reset status

Current status:

```text
Visible protocol Reset: RESERVED / NOT IMPLEMENTED
```

Do not assume `client.reset()` works until the C++ control implementation adds it.

For episodic headless training, verify the current `Environment` binding rather than assuming visible-reset behavior.

---

## 23. Time status

Visible game:

```text
GameTime advances in the running C++ update loop.
Crops advance when days advance.
```

Headless environment:

```text
Environment.step() currently does NOT advance time.
```

This affects policies involving crop maturation, days, seasons, and long-horizon farming cycles.

---

## 24. Python development rules

When adding a new agent:

1. Consume normalized observations.
2. Return an intent/action choice.
3. Let `action_executor.py` select the transport.
4. Let C++ validate the action.
5. Consume the returned result/observation.
6. Keep rewards/learning in Python.
7. Do not duplicate game rules in the agent.

When adding a new C++ action later:

```text
C++ AgentActionType
        ↓
C++ ApplyAgentAction
        ↓
pybind exposure
        ↓
control protocol serialization
        ↓
Python action helper / executor
        ↓
agent may choose it
```

Both transports should stay behaviorally aligned.

---

## 25. Quick API reference

### Headless

```python
import thornfield_cpp
```

Important bound concepts:

```text
thornfield_cpp.Environment
thornfield_cpp.AgentAction
thornfield_cpp.AgentActionType
thornfield_cpp.CropType
AgentObservation binding
```

Primary operations:

```text
env.observe()
env.step(action)
```

### Visible

```text
TCP 127.0.0.1:7879
NDJSON
protocol version 1
```

Primary client concepts:

```text
client.observe()
client.step(...)
client.move(direction)
```

Supported server requests:

```text
Observe
Step
```

Not implemented:

```text
Reset
```

### Choices currently used by agents

```text
Wait
Up
Down
Left
Right
```

### C++ action types available

```text
Wait
Move
Till
Plant
Harvest
```

---

## 26. Source-of-truth order

If this cheat sheet and code ever disagree, use this order:

```text
1. C++ simulation structs / ApplyAgentAction
2. pybind11 thornfield_cpp binding
3. C++ control protocol implementation
4. thornfield-ai/observations/observation_adapter.py
5. thornfield-ai/actions/action_executor.py
6. thornfield-ai/control/client.py
7. this cheat sheet
```

The adapter and executor are intentional Python boundaries. Prefer updating them when transport details change instead of teaching every agent about transport internals.

---

## 27. One-screen summary

```text
HEADLESS
    raw = env.observe()
    obs = normalize_observation(raw)
    choice = agent.choose_action(obs)
    result = execute_headless_action(env, choice)

VISIBLE
    raw = client.observe()
    obs = normalize_observation(raw)
    choice = agent.choose_action(obs)
    result = execute_visible_action(client, choice)

ACTIONS
    Wait
    Move(dx, dy)     cardinal only
    Till
    Plant(crop_type)
    Harvest

C++ OWNS
    legality
    collision
    walkability
    crop/world rules

PYTHON OWNS
    decisions
    policies
    rewards
    learning
    training loops

CONTROL PORT
    7879

TELEMETRY PORT
    7878

CURRENT LIMITATIONS
    visible Reset not implemented
    headless step does not advance game time
```

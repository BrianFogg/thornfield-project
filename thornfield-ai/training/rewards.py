import json
from pathlib import Path

CONFIG_PATH = Path(__file__).resolve().parent.parent / "configs" / "ai.json"
config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))

GAMMA = config["gamma"]

def mature_crop_potential(observation):
    agent = observation["agent"]
    agent_x = agent["grid_x"]
    agent_y = agent["grid_y"]

    nearest_distance = None

    for tile in observation["tiles"]:
        if tile["crop_type"] is None:
            continue

        if tile["growth_stage"] != "Mature":
            continue

        if not tile["walkable"]:
            continue

        dx = abs(tile["x"] - agent_x)
        dy = abs(tile["y"] - agent_y)

        if dx > 3 or dy > 3:
            continue

        distance = dx + dy

        if nearest_distance is None or distance < nearest_distance:
            nearest_distance = distance

    if nearest_distance is None:
        return 0.0

    return 1.0 / (1.0 + nearest_distance)


def determine_reward(action, action_succeeded, observation, next_observation):
    if not action_succeeded:
        base_reward = -1.0
    elif action == "Till":
        base_reward = 3.0
    elif action in ("PlantWheat", "PlantCorn", "PlantCarrot", "PlantPotato"):
        base_reward = 4.0
    elif action == "Harvest":
        base_reward = 10.0
    else:
        base_reward = 0.0

    current_potential = mature_crop_potential(observation)
    next_potential = mature_crop_potential(next_observation)

    shaping_reward = GAMMA * next_potential - current_potential

    return base_reward + shaping_reward
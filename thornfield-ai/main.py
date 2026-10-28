import os
from pathlib import Path
import thornfield_cpp
from actions.movement import move_peasant
from agents.bandit_agent import BanditAgent
from training.rewards import determine_reward

repo_root = Path(os.environ["THORNFIELD_ROOT"])
map_path = repo_root / "thornfield" / "data" / "maps" / "thornfield_farm.map"

env = thornfield_cpp.create_environment_from_map(
    str(map_path),
    1
)
obs = env.reset()

print("Agent start:", obs.agent.grid_x, obs.agent.grid_y)


agent = BanditAgent()
choice = agent.choose_action()
action = move_peasant(choice)
result = env.step(action)
reward = determine_reward(result.action_succeeded)
agent.update(choice, reward)

print("Choice:", choice)
print("Succeeded:", result.action_succeeded)
print("Reward:", reward)
print("Count:", agent.action_counts[choice])
print("Value:", agent.action_values[choice])
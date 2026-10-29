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


#Training Loop
agent = BanditAgent()
for _ in range(100):
    choice = agent.choose_action()
    action = move_peasant(choice)
    result = env.step(action)
    reward = determine_reward(result.action_succeeded)
    agent.update(choice, reward)


print("Agent Position:", result.observation.agent.grid_x, result.observation.agent.grid_y)
print("Action Counts:", agent.action_counts)
print("Action Values:", agent.action_values)
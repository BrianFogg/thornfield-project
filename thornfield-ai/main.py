import os
import time
from pathlib import Path

import thornfield_cpp

from agents.bandit_agent import BanditAgent
from agents.reactive_agent import ReactiveAgent
from agents.neurovis_agent import NeuroVisAgent
from inference.neurovis_bridge import NeuroVisBridge
from control.client import ControlClient
from training.rewards import determine_reward
from observations.observation_adapter import normalize_observation
from actions.action_executor import execute_headless_action, execute_visible_action


RUN_MODE = "visible"
AGENT_TYPE = "neurovis"

STEPS = 100
VISIBLE_STEP_DELAY = 0.35
OBSERVATION_RADIUS = 1


def create_agent(agent_type):
    if agent_type == "bandit":
        return BanditAgent()

    elif agent_type == "reactive":
        return ReactiveAgent()

    elif agent_type == "neurovis":
        bridge = NeuroVisBridge(model_filename="thornmind_version_1.json")

        try:
            bridge.start()
            return NeuroVisAgent(bridge)
        except Exception:
            bridge.stop()
            raise

    raise ValueError(f"Unknown agent type: {agent_type}")

def run_headless(agent):
    repo_root = Path(os.environ["THORNFIELD_ROOT"])
    map_path = (repo_root/ "thornfield"/ "data"/ "maps"/ "thornfield_farm.map")
    env = thornfield_cpp.create_environment_from_map(str(map_path),OBSERVATION_RADIUS)

    observation = env.reset()

    observation = normalize_observation(observation)

    print("Agent start:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])

    for step_number in range(STEPS):
        choice = agent.choose_action(observation)

        result = execute_headless_action(env, choice)

        next_observation = normalize_observation(result.observation)

        reward = determine_reward(result.action_succeeded)
        agent.update(choice, reward)

        done = step_number == STEPS - 1

        if isinstance(agent, NeuroVisAgent):
            experience = agent.record_experience(
                observation,
                choice,
                reward,
                next_observation,
                done
            )

        observation = next_observation

        print(f"Step {step_number + 1}:",choice,"| success:",result.action_succeeded,"| reward:",reward,"| position:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])

    return observation


def run_visible(agent):
    with ControlClient() as client:
        response = client.observe()
        observation = response["observation"]
        observation = normalize_observation(observation)

        print("Agent start:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])

        for step_number in range(STEPS):
            choice = agent.choose_action(observation)

            response = execute_visible_action(client, choice)

            if response["type"] == "error":
                print("Control error:",response["error_message"])
                break

            action_succeeded = response["action_succeeded"]
            next_observation = normalize_observation(response["observation"])

            reward = determine_reward(action_succeeded)
            agent.update(choice, reward)

            done = step_number == STEPS - 1

            if isinstance(agent, NeuroVisAgent):
                experience = agent.record_experience(
                    observation,
                    choice,
                    reward,
                    next_observation,
                    done
                )

            observation = next_observation

            print(f"Step {step_number + 1}:",choice,"| success:",action_succeeded,"| reward:",reward,"| position:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])
            time.sleep(VISIBLE_STEP_DELAY)

        return observation


def print_agent_results(agent):
    if hasattr(agent, "action_counts"):
        print("Action Counts:",agent.action_counts)

    if hasattr(agent, "action_values"):
        print("Action Values:",agent.action_values )


def main():
    print("Run mode:", RUN_MODE)
    print("Agent:", AGENT_TYPE)

    agent = create_agent(AGENT_TYPE)

    try:
        if RUN_MODE == "headless":
            run_headless(agent)

        elif RUN_MODE == "visible":
            run_visible(agent)

        else:
            raise ValueError(f"Unknown run mode: {RUN_MODE}")

        print_agent_results(agent)

    finally:
        if isinstance(agent, NeuroVisAgent):
            agent.bridge.stop()


if __name__ == "__main__":
    main()
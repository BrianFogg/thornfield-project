import os
import time
import json
from pathlib import Path

import thornfield_cpp

from agents.bandit_agent import BanditAgent
from agents.reactive_agent import ReactiveAgent
from agents.external_agent import ExternalAgent
from control.client import ControlClient
from training.rewards import determine_reward
from observations.observation_adapter import normalize_observation
from actions.action_executor import execute_headless_action, execute_visible_action


CONFIG_PATH = Path(__file__).resolve().parent / "configs" / "ai.json"
config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))

RUN_MODE = config["run_mode"]
AGENT_TYPE = config["agent_type"]
STEPS = config["steps"]
VISIBLE_STEP_DELAY = config["visible_step_delay"]
OBSERVATION_RADIUS = config["observation_radius"]
MAP_NAME = config["map_name"]
EPISODE_LENGTH = config["episode_length"]

if EPISODE_LENGTH <= 0:
    raise ValueError("episode_length must be greater than zero")


def create_agent(agent_type):
    if agent_type == "bandit":
        return BanditAgent()

    elif agent_type == "reactive":
        return ReactiveAgent()

    elif agent_type == "external":
        settings = config["external_agent"]
        return ExternalAgent(host=settings["host"],port=settings["port"])

    raise ValueError(f"Unknown agent type: {agent_type}")

def run_headless(agent):
    repo_root = Path(os.environ["THORNFIELD_ROOT"])
    map_path = (repo_root/ "thornfield"/ "data"/ "maps"/ MAP_NAME)
    env = thornfield_cpp.create_environment_from_map(str(map_path),OBSERVATION_RADIUS)

    observation = env.reset()

    observation = normalize_observation(observation)

    print("Agent start:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])

    for step_number in range(STEPS):
        choice = agent.choose_action(observation)

        result = execute_headless_action(env, choice)
        action_succeeded = result.action_succeeded
        next_observation = normalize_observation(result.observation)

        reward = determine_reward(choice, action_succeeded, next_observation)
        agent.update(choice, reward)

        episode_boundary = (step_number + 1) % EPISODE_LENGTH == 0

        done = False

        if isinstance(agent, ExternalAgent):
            experience = agent.record_experience(
                observation,
                choice,
                reward,
                next_observation,
                done,
                action_succeeded
            )

        if episode_boundary and step_number + 1 < STEPS:
            observation = normalize_observation(env.reset())
        else:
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

            time.sleep(VISIBLE_STEP_DELAY)

            next_response = client.observe()
            if next_response["type"] == "error":
                print("Observation error:", next_response["error_message"])
                break

            next_observation = normalize_observation(next_response["observation"])

            reward = determine_reward(choice, action_succeeded, next_observation)
            agent.update(choice, reward)

            done = step_number == STEPS - 1

            if isinstance(agent, ExternalAgent):
                experience = agent.record_experience(
                    observation,
                    choice,
                    reward,
                    next_observation,
                    done,
                    action_succeeded
                )

            observation = next_observation

            print(f"Step {step_number + 1}:",choice,"| success:",action_succeeded,"| reward:",reward,"| position:",observation["agent"]["grid_x"],observation["agent"]["grid_y"])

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
        if isinstance(agent, ExternalAgent):
            agent.close()


if __name__ == "__main__":
    main()
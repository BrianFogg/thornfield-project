def determine_reward(action, action_succeeded, next_observation):
    if not action_succeeded:
        return -1.0

    if action == "Till":
        return 3.0

    if action in ("PlantWheat", "PlantCorn", "PlantCarrot", "PlantPotato"):
        return 4.0

    if action == "Harvest":
        return 10.0

    if action == "Wait":
        return 0.0

    return 0.0
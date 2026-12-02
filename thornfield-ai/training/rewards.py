def determine_reward(action, action_succeeded, next_observation):
    if action_succeeded and action in ("Up", "Down", "Left", "Right"):
        agent = next_observation["agent"]

        for tile in next_observation["tiles"]:
            if tile["x"] == agent["grid_x"] and tile["y"] == agent["grid_y"]:
                if tile["tile_type"] == "Path":
                    return 2.0
                break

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

    return 1.0
def determine_reward(action_succeeded):
    if action_succeeded:
        return 1.0
    return -1.0
import random

class ReactiveAgent:
    def __init__(self):

        self.epsilon = 0.1
        self.actions = ["Up", "Down", "Left", "Right"]
        self.movement_actions = {
            "Up": (0,-1),
            "Down": (0,1),
            "Left": (-1,0),
            "Right": (1,0)
        }
    
    def choose_action(self, observation):
        agent_x = observation["agent"]["grid_x"]
        agent_y = observation["agent"]["grid_y"]

        valid_actions = []

        for tile in observation["tiles"]:
            tile_x = tile["x"]
            tile_y = tile["y"]
            tile_walkable = tile["walkable"]

            if not tile_walkable:
                continue
            
            for action in self.actions:
                if tile_x == agent_x + self.movement_actions[action][0] and tile_y == agent_y + self.movement_actions[action][1]:
                    valid_actions.append(action)

        if len(valid_actions) < 1:
            valid_actions.append("Wait")

        choice =  random.choice(valid_actions)
        return choice

    def update(self, action, reward):
        return
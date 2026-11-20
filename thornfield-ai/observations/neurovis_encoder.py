
def encode_observation(observation):
    directions = [(0, -1), (0, 1), (-1, 0), (1, 0)]

    agent_x = observation["agent"]["grid_x"]
    agent_y = observation["agent"]["grid_y"]

    encoded_observation = [0.0,0.0,0.0,0.0]
    for tile in observation["tiles"]:
        tile_x = tile["x"]
        tile_y = tile["y"]
        tile_walkable = tile["walkable"]

        dx = tile_x - agent_x
        dy = tile_y - agent_y

        for i in range(0,len(directions)):
            if dx == directions[i][0] and dy == directions[i][1] and tile_walkable:
                encoded_observation[i] = 1.0

    return encoded_observation
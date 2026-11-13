
def normalize_observation(observation):
    if isinstance(observation, dict):
        return observation
    else:
        #Normalize if object
        observation_tiles = []
        for tile in observation.tiles:
            observation_tiles.append(
                {
                    "x": tile.x,
                    "y": tile.y,
                    "tile_type": tile.tile_type.name,
                    "walkable": tile.walkable,
                    "crop_type": tile.crop_type.name if tile.crop_type is not None else None,
                    "growth_stage": tile.growth_stage.name if tile.growth_stage is not None else None,
                    "world_object_type": tile.world_object_type.name if tile.world_object_type is not None else None
                }
            )

        return {
            "world_width": observation.world_width,
            "world_height": observation.world_height,
            "day": observation.day,
            "current_season": observation.current_season.name,

            "agent": {
                "grid_x": observation.agent.grid_x,
                "grid_y": observation.agent.grid_y,
                "direction": observation.agent.direction.name,
                "inventory": dict(observation.agent.inventory)
            },
            "tiles": observation_tiles
        }
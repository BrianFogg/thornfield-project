#pragma once

#include <optional>
#include <vector>
#include <map>
#include <string>

#include "world/Tile.h"
#include "world/WorldObject.h"

#include "../Peasant.h"
#include "../Season.h"
#include "../Crop.h"

struct ObservedTile{
    int x = 0;
    int y = 0;
    TileType tile_type{};
    bool walkable = false;
    std::optional<CropType> crop_type;
    std::optional<GrowthStage> growth_stage;
    std::optional<WorldObjectType> world_object_type;
};

struct ObservedAgent{
    int grid_x = 0;
    int grid_y = 0;
    Direction direction = Direction::Down;
    std::map<std::string, int> inventory;
};

struct AgentObservation{
    int world_width = 0;
    int world_height = 0;
    int day = 0;
    Season current_season = Season::Spring;
    ObservedAgent agent;
    std::vector<ObservedTile> tiles;
};
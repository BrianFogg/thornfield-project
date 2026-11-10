#pragma once

#include <optional>
#include "simulation/Crop.h"
#include "WorldObject.h"

enum class TileType {
    Grass,
    Soil,
    Water,
    Stone,
    Path
};

struct Tile {
    TileType type = TileType::Grass;
    std::optional<Crop> crop;
    std::optional<WorldObject> world_object;
};

const char* TileTypeToString(TileType type);
#pragma once

#include <optional>
#include "simulation/Crop.h"

enum class TileType {
    Grass,
    Soil,
    Water,
    Stone
};

struct Tile {
    TileType type = TileType::Grass;
    std::optional<Crop> crop;
};

const char* TileTypeToString(TileType type);
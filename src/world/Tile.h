#pragma once

enum class TileType {
    Grass,
    Soil,
    Water,
    Stone
};

struct Tile {
    TileType type = TileType::Grass;
};
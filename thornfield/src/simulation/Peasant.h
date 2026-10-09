#pragma once

#include "simulation/Crop.h"

class Farm;

enum class Direction{
    Down,
    Left,
    Right,
    Up
};

class Peasant {
private:
    int grid_x = 0;
    int grid_y = 0;

    int wheat_count = 0;
    Direction direction = Direction::Down;

public:
    Peasant() = default;
    Peasant(int grid_x, int grid_y);

    int GetGridX() const {return grid_x;}
    int GetGridY() const {return grid_y;}
    int GetWheatCount() const {return wheat_count;}
    Direction GetDirection() const {return direction;}

    bool TryMove(int dx, int dy, const Farm& farm);
    bool TillCurrentTile(Farm& farm);
    bool PlantCurrentTile(Farm& farm, CropType crop_type);

    bool HarvestCurrentTile(Farm& farm);

    void SetGridPosition(int x, int y){grid_x = x;grid_y = y;}
};
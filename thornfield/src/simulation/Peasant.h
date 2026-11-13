#pragma once

#include <map>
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

    std::map<CropType, int> inventory;
    Direction direction = Direction::Down;

public:
    Peasant() = default;
    Peasant(int grid_x, int grid_y);

    int GetGridX() const {return grid_x;}
    int GetGridY() const {return grid_y;}
    int GetCropCount(CropType type) const;
    const std::map<CropType, int>& GetInventory() const {return inventory;}
    Direction GetDirection() const {return direction;}

    bool TryMove(int dx, int dy, const Farm& farm);
    bool TillCurrentTile(Farm& farm);
    bool PlantCurrentTile(Farm& farm, CropType crop_type);

    bool HarvestCurrentTile(Farm& farm);

    void SetGridPosition(int x, int y){grid_x = x;grid_y = y;}
};
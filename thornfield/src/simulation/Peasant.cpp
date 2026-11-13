#include "Peasant.h"
#include "world/Farm.h"
#include "CropDefinition.h"

#include <optional>

Peasant::Peasant(int grid_x, int grid_y)
    : grid_x(grid_x),grid_y(grid_y)
{}

bool Peasant::TryMove(int dx, int dy, const Farm& farm){
    int target_x = grid_x + dx;
    int target_y = grid_y + dy;

    if (!farm.IsWalkable(target_x,target_y)){
        return false;
    }

    if (dx < 0){direction=Direction::Left;}
    else if (dx > 0){direction=Direction::Right;}
    else if (dy < 0){direction=Direction::Up;}
    else if (dy > 0){direction=Direction::Down;}

    grid_x = target_x;
    grid_y = target_y;
    return true;
}

bool Peasant::TillCurrentTile(Farm& farm){
    return farm.TillTile(grid_x,grid_y);
}

bool Peasant::PlantCurrentTile(Farm& farm, CropType crop_type){
    return farm.PlantCrop(grid_x,grid_y,crop_type);
}

bool Peasant::HarvestCurrentTile(Farm& farm){
    std::optional<CropType> harvested_crop = farm.HarvestCrop(grid_x,grid_y);
    if (!harvested_crop){return false;}

    const CropDefinition& definition = GetCropDefinition(*harvested_crop);
    inventory[*harvested_crop]+=definition.harvest_quantity;

    return true;
}

int Peasant::GetCropCount(CropType type) const{
    auto iter = inventory.find(type);
    if (iter != inventory.end()){
        return iter->second;
    }
    return 0;
}
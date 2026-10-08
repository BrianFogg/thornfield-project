#include "Peasant.h"
#include "world/Farm.h"

bool Peasant::TryMove(int dx, int dy, const Farm& farm){
    int target_x = grid_x + dx;
    int target_y = grid_y + dy;

    if (!farm.IsWalkable(target_x,target_y)){
        return false;
    }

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
    
    switch(harvested_crop.value()){
        case CropType::Wheat:
            wheat_count+=1;
    }
    return true;
}
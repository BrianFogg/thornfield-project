#include "Farm.h"
#include <stdexcept>

Farm::Farm()
    : width(10),height(10),tiles(width * height)
{}

Farm::Farm(int width, int height)
    : width(width),height(height)
{
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Farm dimensions must be positive");
    }

    tiles.resize(width * height);
}

Tile& Farm::GetTile(int x, int y){
    if (!IsInBounds(x, y)) {
        throw std::out_of_range("Farm coordinates out of bounds");
    }
    return tiles.at(y * width + x);
}

const Tile& Farm::GetTile(int x, int y) const{
    if (!IsInBounds(x, y)) {
        throw std::out_of_range("Farm coordinates out of bounds");
    }
    return tiles.at(y * width + x);
}

bool Farm::IsInBounds(int x, int y) const{
    if (x < 0){return false;}
    if (y < 0){return false;}
    if (x >= width){return false;}
    if (y >= height){return false;}
    return true;
}

bool Farm::IsWalkable(int x, int y) const{
    if (!IsInBounds(x, y)){return false;}

    const Tile& tile = GetTile(x,y);
    if (tile.world_object.has_value()){
        switch(tile.world_object->type){
            case(WorldObjectType::Tree):
                return false;
            case(WorldObjectType::Fence):
                return false;
            case(WorldObjectType::House):
                return false;
            case(WorldObjectType::Sign):
                return false;
            case(WorldObjectType::Rock):
                return false;
            case(WorldObjectType::Bridge):
                return true;
            case(WorldObjectType::Flower):
                break;
        }
    }

    switch(tile.type){
        case (TileType::Grass):
            return true;
        case (TileType::Soil):
            return true;
        case(TileType::Path):
            return true;
        case(TileType::Water):
            return false;
        case(TileType::Stone):
            return false;
    }
    return false;
}

bool Farm::HasCrop(int x, int y) const {
    if (!IsInBounds(x, y)){return false;}
    return GetTile(x,y).crop.has_value();
}

bool Farm::TillTile(int x, int y){
    if (!IsInBounds(x, y)){return false;}
    Tile& current_tile = GetTile(x, y);
    if (current_tile.type != TileType::Grass){return false;}

    current_tile.type = TileType::Soil;
    return true;
}

bool Farm::PlantCrop(int x, int y, CropType crop_type){
    if (!IsInBounds(x, y)){return false;}
    Tile& current_tile = GetTile(x, y);
    if (current_tile.type != TileType::Soil){return false;}
    if (current_tile.crop.has_value()){return false;}

    current_tile.crop.emplace(crop_type);
    return true;
}

void Farm::AdvanceCrops(int days){
    for (int x =0;x < width;x++){
        for (int y =0;y < height;y++){
            Tile& current_tile = GetTile(x, y);
            int remaining_days = days;
            if (current_tile.crop.has_value()){
                while(remaining_days > 0){
                    current_tile.crop->AdvanceDay();
                    remaining_days-=1;
                }
            }
        }
    }
}

std::optional<CropType> Farm::HarvestCrop(int x, int y){
    if (!IsInBounds(x, y)){return std::nullopt;}
    Tile& current_tile = GetTile(x, y);
    if (current_tile.crop.has_value()){
        if (current_tile.crop->GetGrowthStage() != GrowthStage::Mature){return std::nullopt;}
        CropType crop = current_tile.crop->GetType();
        current_tile.crop.reset();
        return crop;
    }
    return std::nullopt;
}

int Farm::GetMovementCost(int x, int y) const {
    const Tile& tile = GetTile(x, y);

    if (tile.world_object.has_value()){
        if (tile.world_object->type == WorldObjectType::Bridge){
            return 1;
        }
    }

    switch (tile.type) {
        case TileType::Grass:
            return 1;
        case TileType::Path:
            return 1;
        case TileType::Soil:
            return 2;
        default:
            return 99;
    }
}
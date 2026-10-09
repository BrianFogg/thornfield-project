#include "Tile.h"

const char* TileTypeToString(TileType type){
    switch(type){
        case(TileType::Grass):
            return "Grass";
        case(TileType::Soil):
            return "Soil";
        case(TileType::Water):
            return "Water";
        case(TileType::Stone):
            return "Stone";
    }
    return "Unknown";
}
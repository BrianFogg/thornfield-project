#include "Farm.h"
#include <stdexcept>

Farm::Farm()
    : tiles(width * height)
{}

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
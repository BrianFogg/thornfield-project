#pragma once
#include <vector>
#include <optional>

#include "Tile.h"

class Farm {
private:
    int width;
    int height;
    std::vector<Tile> tiles;
public:
    Farm();
    Farm(int width,int height);

    Tile& GetTile(int x, int y);
    const Tile& GetTile(int x, int y) const;

    bool IsInBounds(int x, int y) const;
    bool IsWalkable(int x, int y) const;

    int GetWidth() const {return width;}
    int GetHeight() const {return height;}

    bool HasCrop(int x, int y) const;
    bool TillTile(int x, int y);
    bool PlantCrop(int x, int y, CropType crop_type);
    void AdvanceCrops(int days);

    std::optional<CropType> HarvestCrop(int x, int y);
    int GetMovementCost(int x, int y) const;
};

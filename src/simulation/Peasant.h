#pragma once

class Farm;

class Peasant {
private:
    int grid_x = 0;
    int grid_y = 0;

public:
    Peasant() = default;

    int GetGridX() const {return grid_x;}
    int GetGridY() const {return grid_y;}

    bool TryMove(int dx, int dy, const Farm& farm);

};
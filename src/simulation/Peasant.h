#pragma once

class Peasant {
private:
    int grid_x = 0;
    int grid_y = 0;

public:
    Peasant() = default;

    int GetX() const {return grid_x;}
    int GetY() const {return grid_y;}

};
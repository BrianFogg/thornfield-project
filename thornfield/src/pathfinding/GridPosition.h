#pragma once

struct GridPosition {
    int x = 0;
    int y = 0;

    bool operator==(const GridPosition& other) const {
        return x == other.x && y == other.y;
    }
};
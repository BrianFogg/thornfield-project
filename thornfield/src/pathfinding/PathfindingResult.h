#pragma once

#include "GridPosition.h"
#include <vector>

struct PathfindingResult{
    bool found = false;
    std::vector<GridPosition> visited;
    std::vector<GridPosition> path;
};
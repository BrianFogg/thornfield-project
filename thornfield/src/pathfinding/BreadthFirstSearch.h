#pragma once

#include "PathfindingResult.h"
#include "GridPosition.h"
#include "../world/Farm.h"

PathfindingResult RunBreadthFirstSearch(const Farm& farm,GridPosition start, GridPosition goal);
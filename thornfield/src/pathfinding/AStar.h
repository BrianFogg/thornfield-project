#pragma once

#include "PathfindingResult.h"
#include "GridPosition.h"
#include "../world/Farm.h"

PathfindingResult RunAStar(const Farm& farm,GridPosition start, GridPosition goal);
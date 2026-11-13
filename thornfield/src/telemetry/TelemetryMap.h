#pragma once
#include <string>
#include <vector>
#include <optional>

#include "world/Farm.h"

class Farm;

struct TelemetryMapObject{
    std::string type;
    int footprint_width = 1;
    int footprint_height = 1;
    int local_x = 0;
    int local_y = 0;
};

struct TelemetryMapWorld {
    int width = 0;
    int height = 0;
};

struct TelemetryMapTile{
    std::string type;
    std::optional<std::string> crop;
    std::optional<TelemetryMapObject> world_object;
};

struct TelemetryMap{
    std::string protocol = "thornfield-telemetry";
    int version = 2;
    std::string type = "map";
    TelemetryMapWorld world;
    std::vector<TelemetryMapTile> tiles;
};

TelemetryMap BuildTelemetryMap(const Farm& farm);
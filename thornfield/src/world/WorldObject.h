#pragma once

enum class WorldObjectType{
    Tree,
    Fence,
    House,
    Bridge,
    Flower,
    Sign,
    Rock,
};

struct WorldObject{
    WorldObjectType type;

    int footprint_width  = 1;
    int footprint_height = 1;

    int local_x = 0;
    int local_y = 0;
};

const char* WorldObjectTypeToString(WorldObjectType type);
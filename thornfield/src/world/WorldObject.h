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
};

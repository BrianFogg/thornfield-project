#include "WorldObject.h"

const char* WorldObjectTypeToString(WorldObjectType type){
    switch(type){
        case(WorldObjectType::Bridge):
            return "Bridge";
        case(WorldObjectType::Fence):
            return "Fence";
        case(WorldObjectType::Flower):
            return "Flower";
        case(WorldObjectType::House):
            return "House";
        case(WorldObjectType::Rock):
            return "Rock";
        case(WorldObjectType::Sign):
            return "Sign";
        case(WorldObjectType::Tree):
            return "Tree";
    }
    return "Unknown";
}
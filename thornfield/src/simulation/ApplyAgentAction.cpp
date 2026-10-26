#include "ApplyAgentAction.h"
#include "world/Farm.h"

#include <cstdlib>

bool ApplyAgentAction(
    Peasant& peasant,
    Farm& farm,
    const AgentAction& action
){
    switch(action.type){
        case AgentActionType::Wait:
            return true;

        case AgentActionType::Move:
            if (std::abs(action.dx) + std::abs(action.dy) != 1) {
                return false;
            }
            return peasant.TryMove(action.dx, action.dy, farm);

        case AgentActionType::Till:
            return peasant.TillCurrentTile(farm);

        case AgentActionType::Plant:
            if (!action.crop_type.has_value()) {
                return false;
            }
            return peasant.PlantCurrentTile(farm, action.crop_type.value());

        case AgentActionType::Harvest:
            return peasant.HarvestCurrentTile(farm);
    }
    return false;  
}
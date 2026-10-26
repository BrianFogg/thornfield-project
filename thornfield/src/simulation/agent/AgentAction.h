#pragma once

#include <optional>

#include "../Crop.h"

enum class AgentActionType {
    Wait,
    Move,
    Till,
    Plant,
    Harvest,
};

struct AgentAction {
    AgentActionType type = AgentActionType::Wait;
    int dx = 0;
    int dy = 0;
    std::optional<CropType> crop_type;
};
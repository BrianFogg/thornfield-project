#pragma once

#include "../Peasant.h"
#include "AgentAction.h"

class Farm;

bool ApplyAgentAction(
    Peasant& peasant,
    Farm& farm,
    const AgentAction& action
);


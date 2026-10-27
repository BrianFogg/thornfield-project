#pragma once

#include "simulation/agent/AgentObservation.h"

struct StepResult{
    AgentObservation observation;
    bool action_succeeded = false;
};
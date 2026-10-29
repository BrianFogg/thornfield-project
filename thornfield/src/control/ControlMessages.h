#pragma once

#include <string>
#include <optional>
#include "simulation/agent/AgentAction.h"
#include "simulation/agent/AgentObservation.h"

enum class ControlRequestType{
    Observe,
    Step,
    Reset
};

enum class ControlResponseType{
    Observation,
    StepResult,
    ResetResult,
    Error,
};

struct ControlRequest{
    int version = 1;
    int id = 0;
    ControlRequestType type = ControlRequestType::Observe;
    std::optional<AgentAction> action;
};

struct ControlResponse{
    int version = 1;
    int id = 0;
    ControlResponseType type = ControlResponseType::Error;
    std::optional<AgentObservation> observation;
    std::optional<bool> action_succeeded;
    std::optional<std::string> error_message;
};
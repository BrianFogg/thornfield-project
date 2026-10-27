#pragma once

#include "AgentObservation.h"

class Farm;
class Peasant;
class GameTime;

AgentObservation BuildAgentObservation(
    const Farm& farm,
    const Peasant& peasant,
    const GameTime& game_time,
    int observation_radius
);
#pragma once

#include "world/Farm.h"
#include "simulation/Peasant.h"
#include "simulation/GameTime.h"
#include "simulation/agent/AgentAction.h"
#include "simulation/agent/AgentObservation.h"
#include "simulation/environment/StepResult.h"

class Environment {
    private:

        Farm initial_farm;
        Peasant initial_peasant;
        GameTime initial_game_time;

        Farm current_farm;
        Peasant current_peasant;
        GameTime current_game_time;

        int observation_radius = 0;

    public:
        Environment(Farm farm,Peasant peasant,GameTime game_time);
        Environment(Farm farm,Peasant peasant,GameTime game_time,int observation_radius);

        AgentObservation reset();
        StepResult step(const AgentAction& action);
        AgentObservation observe() const;
    };
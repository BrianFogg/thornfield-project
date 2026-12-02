#include "Environment.h"
#include "simulation/agent/BuildAgentObservation.h"
#include "simulation/agent/ApplyAgentAction.h"

#include <algorithm>

Environment::Environment(
    Farm farm,
    Peasant peasant,
    GameTime game_time,
    int observation_radius) : 
    initial_farm(farm),initial_peasant(peasant),initial_game_time(game_time),
    current_farm(initial_farm),current_peasant(initial_peasant),current_game_time(initial_game_time),
    observation_radius(std::max(0, observation_radius))
    {}

Environment::Environment(
    Farm farm,
    Peasant peasant,
    GameTime game_time) : 
    Environment(farm,peasant,game_time,0){}


AgentObservation Environment::observe() const{
    return BuildAgentObservation(
    current_farm,
    current_peasant,
    current_game_time,
    observation_radius
    );
}

AgentObservation Environment::reset(){

    current_farm = initial_farm;
    current_peasant = initial_peasant;
    current_game_time = initial_game_time;

    return observe();
}

StepResult Environment::step(const AgentAction& action){
    bool succeeded = ApplyAgentAction(
        current_peasant,
        current_farm,
        action
    );

    int days_advanced = current_game_time.Update(1.0f);

    if (days_advanced > 0) {
        current_farm.AdvanceCrops(days_advanced);
    }

    StepResult result;
    result.action_succeeded = succeeded;
    result.observation = observe();

    return result;
}
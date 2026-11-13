#include "BuildAgentObservation.h"

#include "world/Farm.h"
#include "simulation/Peasant.h"
#include "simulation/GameTime.h"

AgentObservation BuildAgentObservation(
    const Farm& farm,
    const Peasant& peasant,
    const GameTime& game_time,
    int observation_radius
){
    AgentObservation observation;
    
    observation.world_width = farm.GetWidth();
    observation.world_height  = farm.GetHeight();
    observation.day = game_time.GetDay();
    observation.current_season = game_time.GetSeason();

    observation.agent.grid_x = peasant.GetGridX();
    observation.agent.grid_y = peasant.GetGridY();
    observation.agent.direction = peasant.GetDirection();

    for (const auto& [crop_type, quantity] : peasant.GetInventory()) {
        std::string crop = CropTypeToString(crop_type);
        observation.agent.inventory[crop] = quantity;
    }

    if (observation_radius < 0) { observation_radius = 0;}

    int center_x = peasant.GetGridX();
    int center_y = peasant.GetGridY();

    for (int y = center_y - observation_radius; y <= center_y + observation_radius; ++y) {
        for (int x = center_x - observation_radius; x <= center_x + observation_radius; ++x) {

            if (!farm.IsInBounds(x, y)) {continue;}

            const Tile& tile = farm.GetTile(x, y);

            ObservedTile observed_tile;
            observed_tile.x = x;
            observed_tile.y = y;
            observed_tile.tile_type = tile.type;
            observed_tile.walkable = farm.IsWalkable(x, y);

            if (tile.crop.has_value()) {
                observed_tile.crop_type = tile.crop->GetType();
                observed_tile.growth_stage = tile.crop->GetGrowthStage();
            }

            if (tile.world_object.has_value()) {
                observed_tile.world_object_type = tile.world_object->type;
            }

            observation.tiles.push_back(observed_tile);
        }
    }

    return observation;
}
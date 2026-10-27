#include "EnvironmentFactory.h"
#include "simulation/Peasant.h"
#include "simulation/GameTime.h"
#include "world/MapLoader.h"

Environment CreateEnvironmentFromMap(
    const std::string& map_path,
    int observation_radius
){
    LoadedMap map = LoadFromFile(map_path);
    Peasant peasant = Peasant(map.spawn_x,map.spawn_y);
    GameTime game_time;

    return Environment(map.farm,peasant,game_time,observation_radius);
}

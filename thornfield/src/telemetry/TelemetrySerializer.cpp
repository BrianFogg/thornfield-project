#include "TelemetrySnapshot.h"
#include "TelemetrySerializer.h"
#include <nlohmann/json.hpp>
#include "TelemetryMap.h"

#include <utility>

using json = nlohmann::json;

std::string SerializeTelemetrySnapshot(const TelemetrySnapshot& snapshot) {
    json root = json::object();

    root["protocol"] = snapshot.protocol;
    root["version"] = snapshot.version;
    root["type"] = snapshot.type;

    root["world"] = {
        {"width", snapshot.world.width},
        {"height", snapshot.world.height},
        {"day", snapshot.world.day},
        {"season", snapshot.world.season}
    };

    //Agents
    root["agents"] = json::array();

    for (const TelemetryAgent& agent : snapshot.agents) {
        json agent_json = {
            {"id", agent.id},
            {"grid_x", agent.grid_x},
            {"grid_y", agent.grid_y},
            {"direction", agent.direction},
            {"inventory", agent.inventory},
            {"controller", agent.controller}
        };

        if (agent.goal.has_value()) {
            agent_json["goal"] = {
                {"x", agent.goal->x},
                {"y", agent.goal->y}
            };
        } else {
            agent_json["goal"] = nullptr;
        }

        agent_json["pathfinding"] = {
            {"algorithm", agent.pathfinding.algorithm},
            {"found", agent.pathfinding.found},
            {"active", agent.pathfinding.active},
            {"planned_steps", agent.pathfinding.planned_steps},
            {"remaining_steps", agent.pathfinding.remaining_steps},
            {"discovered_count", agent.pathfinding.discovered_count}
        };

        root["agents"].push_back(agent_json);
    }

    //Events
    root["session_id"] = snapshot.session_id;
    root["events"] = json::array();

    for (const TelemetryEvent& event : snapshot.events){
        root["events"].push_back({
            {"sequence", event.sequence},
            {"message", event.message}
        });
    }

    return root.dump();
}


std::string SerializeTelemetryMap(const TelemetryMap& map){
    json root = json::object();

    root["protocol"] = map.protocol;
    root["version"] = map.version;
    root["type"] = map.type;

    root["world"] = {
        {"width", map.world.width},
        {"height", map.world.height}
    };

    root["tiles"] = json::array();

    for (const TelemetryMapTile& tile : map.tiles){
        json tile_json = {
            {"type", tile.type},
            {"crop", nullptr},
            {"world_object", nullptr}
        };

        if (tile.crop){
            tile_json["crop"] = *tile.crop;
        }

        if (tile.world_object){
            const TelemetryMapObject& object = *tile.world_object;

            tile_json["world_object"] = {
                {"type", object.type},
                {"footprint_width", object.footprint_width},
                {"footprint_height", object.footprint_height},
                {"local_x", object.local_x},
                {"local_y", object.local_y}
            };
        }

        root["tiles"].push_back(std::move(tile_json));
    }

    return root.dump();
}
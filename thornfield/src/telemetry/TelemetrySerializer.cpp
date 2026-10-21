#include "TelemetrySnapshot.h"
#include "TelemetrySerializer.h"
#include <nlohmann/json.hpp>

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

    root["agents"] = json::array();

    for (const TelemetryAgent& agent : snapshot.agents) {
        json agent_json = {
            {"id", agent.id},
            {"grid_x", agent.grid_x},
            {"grid_y", agent.grid_y},
            {"direction", agent.direction},
            {"wheat", agent.wheat},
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

    return root.dump();
}
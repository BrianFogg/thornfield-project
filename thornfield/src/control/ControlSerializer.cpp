#include "ControlSerializer.h"

#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

namespace{
    ControlRequestType ConvertRequestType(const std::string& type)
    {
        if (type == "observe"){return ControlRequestType::Observe;}
        else if (type == "step"){return ControlRequestType::Step;}
        else if (type == "reset"){return ControlRequestType::Reset;}
        else {throw std::runtime_error("Failed to identify control request type");}
    }

    AgentActionType ConvertActionType(const std::string& type)
    {
        if (type == "Wait"){return AgentActionType::Wait;}
        else if (type == "Move"){return AgentActionType::Move;}
        else if (type == "Till"){return AgentActionType::Till;}
        else if (type == "Plant"){return AgentActionType::Plant;}
        else if (type == "Harvest"){return AgentActionType::Harvest;}
        else {throw std::runtime_error("Failed to identify agent action type");}
    }

    CropType ConvertCropType(const std::string& type)
    {
        if (type == "Wheat"){return CropType::Wheat;}
        else {throw std::runtime_error("Failed to identify crop type");}
    }

    std::string ConvertResponseType(ControlResponseType type)
    {
        if (type == ControlResponseType::Observation){return "observation";}
        else if (type == ControlResponseType::StepResult){return "step_result";}
        else if (type == ControlResponseType::ResetResult){return "reset_result";}
        else if (type == ControlResponseType::Error){return "error";}
        else {throw std::runtime_error("Failed to identify control response type");}
    }

    std::string ConvertSeason(Season season)
    {
        if (season == Season::Spring){return "Spring";}
        else if (season == Season::Summer){return "Summer";}
        else if (season == Season::Autumn){return "Autumn";}
        else if (season == Season::Winter){return "Winter";}
        else {throw std::runtime_error("Failed to identify season");}
    }

    std::string ConvertDirection(Direction direction)
    {
        if (direction == Direction::Up){return "Up";}
        else if (direction == Direction::Down){return "Down";}
        else if (direction == Direction::Left){return "Left";}
        else if (direction == Direction::Right){return "Right";}
        else {throw std::runtime_error("Failed to identify direction");}
    }

    std::string ConvertTileType(TileType type)
    {
        if (type == TileType::Grass){return "Grass";}
        else if (type == TileType::Soil){return "Soil";}
        else if (type == TileType::Water){return "Water";}
        else if (type == TileType::Stone){return "Stone";}
        else if (type == TileType::Path){return "Path";}
        else {throw std::runtime_error("Failed to identify tile type");}
    }

    std::string ConvertCropTypeToString(CropType type)
    {
        if (type == CropType::Wheat){return "Wheat";}
        else {throw std::runtime_error("Failed to identify crop type");}
    }

    std::string ConvertGrowthStage(GrowthStage stage)
    {
        if (stage == GrowthStage::Seed){return "Seed";}
        else if (stage == GrowthStage::Sprout){return "Sprout";}
        else if (stage == GrowthStage::Growing){return "Growing";}
        else if (stage == GrowthStage::Mature){return "Mature";}
        else {throw std::runtime_error("Failed to identify growth stage");}
    }

    std::string ConvertWorldObjectType(WorldObjectType type)
    {
        if (type == WorldObjectType::Tree){return "Tree";}
        else if (type == WorldObjectType::Fence){return "Fence";}
        else if (type == WorldObjectType::House){return "House";}
        else if (type == WorldObjectType::Bridge){return "Bridge";}
        else if (type == WorldObjectType::Flower){return "Flower";}
        else if (type == WorldObjectType::Sign){return "Sign";}
        else if (type == WorldObjectType::Rock){return "Rock";}
        else {throw std::runtime_error("Failed to identify world object type");}
    }

    json ConvertObservation(const AgentObservation& observation)
    {
        json root = json::object();

        root["world_width"] = observation.world_width;
        root["world_height"] = observation.world_height;
        root["day"] = observation.day;
        root["current_season"] = ConvertSeason(observation.current_season);

        root["agent"] = {
            {"grid_x", observation.agent.grid_x},
            {"grid_y", observation.agent.grid_y},
            {"direction", ConvertDirection(observation.agent.direction)},
            {"wheat_count", observation.agent.wheat_count}
        };

        root["tiles"] = json::array();

        for (const ObservedTile& tile : observation.tiles)
        {
            json tile_json = json::object();

            tile_json["x"] = tile.x;
            tile_json["y"] = tile.y;
            tile_json["tile_type"] = ConvertTileType(tile.tile_type);
            tile_json["walkable"] = tile.walkable;

            if (tile.crop_type.has_value()){
                tile_json["crop_type"] = ConvertCropTypeToString(*tile.crop_type);
            }
            else{
                tile_json["crop_type"] = nullptr;
            }

            if (tile.growth_stage.has_value()){
                tile_json["growth_stage"] = ConvertGrowthStage(*tile.growth_stage);
            }
            else{
                tile_json["growth_stage"] = nullptr;
            }

            if (tile.world_object_type.has_value()){
                tile_json["world_object_type"] = ConvertWorldObjectType(*tile.world_object_type);
            }
            else{
                tile_json["world_object_type"] = nullptr;
            }

            root["tiles"].push_back(tile_json);
        }

        return root;
    }
}

ControlRequest ParseControlRequest(const std::string& message){
    json root = json::parse(message);

    ControlRequest request;

    request.version = root.at("version").get<int>();
    request.id = root.at("id").get<int>();

    std::string type = root.at("type").get<std::string>();
    request.type = ConvertRequestType(type);

    if (request.version != 1){
        throw std::runtime_error("Unsupported control protocol version");
    }

    if (request.type == ControlRequestType::Step){
        if (!root.contains("action")){
            throw std::runtime_error("Step request missing action");
        }

        json action_json = root.at("action");

        AgentAction action;

        action.type = ConvertActionType(action_json.at("type").get<std::string>());

        action.dx = action_json.value("dx", 0);
        action.dy = action_json.value("dy", 0);

        if (
            action_json.contains("crop_type") &&
            !action_json["crop_type"].is_null()
        )
        {
            action.crop_type = ConvertCropType(
                action_json["crop_type"].get<std::string>()
            );
        }

        request.action = action;
    }

    return request;
}

std::string SerializeControlResponse(const ControlResponse& response){
    json root = json::object();

    root["version"] = response.version;
    root["id"] = response.id;
    root["type"] = ConvertResponseType(response.type);

    if (response.action_succeeded.has_value()){
        root["action_succeeded"] = *response.action_succeeded;
    }
    else{
        root["action_succeeded"] = nullptr;
    }

    if (response.error_message.has_value()){
        root["error_message"] = *response.error_message;
    }
    else{
        root["error_message"] = nullptr;
    }

    if (response.observation.has_value()){
        root["observation"] = ConvertObservation(*response.observation);
    }
    else{
        root["observation"] = nullptr;
    }

    return root.dump();
}
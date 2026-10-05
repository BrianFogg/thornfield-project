#include "Island.h"
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>
#include <iostream>
#include <vector>

bool Island::LoadFromFile(const std::string& file_path){

    std::ifstream file(file_path);
    if (!file){return false;}

    nlohmann::json island_json;
    try {
        file >> island_json;

        id = island_json.at("id").get<std::string>();
        name = island_json.at("name").get<std::string>();
        terrain_path = island_json.at("base_terrain").get<std::string>();

        world_width = island_json.at("world_width").get<float>();
        world_height = island_json.at("world_height").get<float>();
        Peasant_spawn_x = island_json.at("Peasant_spawn").at("x").get<float>();
        Peasant_spawn_y = island_json.at("Peasant_spawn").at("y").get<float>();

        tile_size = island_json.at("tile_size").get<int>();

        objects.clear();
        const nlohmann::json& object_array = island_json.at("objects");

        for (std::size_t o = 0;o < object_array.size();o++){
            const nlohmann::json& object_json = object_array.at(o);
            WorldObject obj = {
                object_json.at("type").get<std::string>(),
                object_json.at("x").get<float>(),
                object_json.at("y").get<float>(),
                object_json.at("width").get<float>(),
                object_json.at("height").get<float>(),
                object_json.at("collidable").get<bool>(),
            };
            objects.push_back(obj);
        }

    }catch (const nlohmann::json::exception& error){
        std::cerr << "Failed to load island JSON '" 
              << file_path 
              << "': " 
              << error.what() 
              << '\n';
        return false;
    }

    return true;
}
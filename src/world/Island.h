#pragma once
#include <string>
#include <vector>

struct WorldObject {
    std::string type;
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    bool collidable = false;
};

class Island{
    private:
        std::string id;
        std::string name;
        std::string terrain_path;
        
        float world_width = 0.0f;
        float world_height = 0.0f; 
        float Peasant_spawn_x = 0.0f;
        float Peasant_spawn_y = 0.0f;

        int tile_size = 0;
        std::vector<WorldObject> objects;

    public:
        Island() = default;
        
        const std::string& GetId() const {return id;}
        const std::string& GetName() const {return name;}
        const std::string& GetTerrainPath() const {return terrain_path;}

        float GetWorldWidth() const {return world_width;}
        float GetWorldHeight() const {return world_height;}
        float GetPeasantSpawnX() const {return Peasant_spawn_x;}
        float GetPeasantSpawnY() const {return Peasant_spawn_y;}

        int GetTileSize() const {return tile_size;}

        bool LoadFromFile(const std::string& file_path);
        const std::vector<WorldObject>& GetObjects() const { return objects; }
    };
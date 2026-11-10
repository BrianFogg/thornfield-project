#include "MapLoader.h"
#include <fstream>
#include <stdexcept>
#include <limits>

LoadedMap LoadFromFile(const std::string& path) {
    std::ifstream file(path);

    if (!file) {throw std::runtime_error("Opening file has failed");}

    int width;
    int height;

    file >> width >> height;

    if (!file) {throw std::runtime_error("Failed to read map dimensions");}

    Farm farm(width, height);
    LoadedMap map{farm, -1, -1};

    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string line;
    int line_count = 0;
    int spawn_count = 0;

    constexpr int house_width = 6;
    constexpr int house_height = 3;

    while (std::getline(file, line)) {

        if (line_count >= height) {throw std::runtime_error("Map has too many rows");}
        if (!line.empty() && line.back() == '\r') {line.pop_back();}
        if (static_cast<int>(line.size()) != width) {throw std::runtime_error("Map row has incorrect width");}

        for (int i = 0; i < width; i++) {
            Tile& tile = farm.GetTile(i, line_count);
            switch (line[i]) {
                case 'G':
                    tile.type = TileType::Grass;
                    break;
                case 'S':
                    tile.type = TileType::Soil;
                    break;
                case 'W':
                    tile.type = TileType::Water;
                    break;
                case 'R':
                    tile.type = TileType::Stone;
                    break;
                case 'D':
                    tile.type = TileType::Path;
                    break;
                case 'B':
                    tile.type = TileType::Water;
                    tile.world_object = WorldObject{WorldObjectType::Bridge,1,1,0,0};
                    break;
                case 'T':
                    tile.type = TileType::Grass;
                    tile.world_object = WorldObject{WorldObjectType::Tree,1,1,0,0};
                    break;
                case 'F':
                    tile.type = TileType::Grass;
                    tile.world_object = WorldObject{WorldObjectType::Fence,1,1,0,0};
                    break;

                case 'H': {
                    if (i + house_width > width) {
                        throw std::runtime_error("House footprint exceeds map width");
                    }

                    if (line_count + house_height > height) {
                        throw std::runtime_error("House footprint exceeds map height");
                    }

                    for (int local_y = 0; local_y < house_height; local_y++) {
                        for (int local_x = 0; local_x < house_width; local_x++) {
                            Tile& house_tile = farm.GetTile(
                                i + local_x,
                                line_count + local_y
                            );

                            house_tile.type = TileType::Grass;
                            house_tile.world_object = WorldObject{WorldObjectType::House,house_width,house_height,local_x,local_y};
                        }
                    }

                    break;
                }
                case 'L':
                    tile.type = TileType::Grass;
                    tile.world_object = WorldObject{WorldObjectType::Flower,1,1,0,0};
                    break;
                case 'N':
                    tile.type = TileType::Grass;
                    tile.world_object = WorldObject{WorldObjectType::Sign,1,1,0,0};
                    break;
                case 'O':
                    tile.type = TileType::Grass;
                    tile.world_object = WorldObject{WorldObjectType::Rock,1,1,0,0};
                    break;
                case 'P':
                    tile.type = TileType::Grass;

                    map.spawn_x = i;
                    map.spawn_y = line_count;

                    spawn_count++;
                    break;

                default:
                    throw std::runtime_error("Unknown map character");
            }
        }

        line_count++;
    }

    if (line_count != height) {throw std::runtime_error("Map has incorrect number of rows");}
    if (spawn_count != 1) {throw std::runtime_error("Map must contain exactly one peasant spawn");}

    map.farm = farm;
    return map;
}
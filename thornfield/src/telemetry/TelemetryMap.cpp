#include <utility>

#include "TelemetryMap.h"
#include "world/Farm.h"

TelemetryMap BuildTelemetryMap(const Farm& farm){
    TelemetryMap map;

    map.world.width = farm.GetWidth();
    map.world.height = farm.GetHeight();

    map.tiles.reserve(static_cast<std::size_t>(farm.GetWidth()) * farm.GetHeight());

    for (int y = 0;y < farm.GetHeight();y++){
        for (int x = 0;x < farm.GetWidth();x++){
            const Tile& tile = farm.GetTile(x,y);

            TelemetryMapTile map_tile;
            map_tile.type = TileTypeToString(tile.type);

            if (tile.crop){
                map_tile.crop = CropTypeToString(tile.crop->GetType());
            }

            if (tile.world_object){
                TelemetryMapObject object;

                object.footprint_height = tile.world_object->footprint_height;
                object.footprint_width = tile.world_object->footprint_width;
                object.local_x = tile.world_object->local_x;
                object.local_y = tile.world_object->local_y;
                object.type = WorldObjectTypeToString(tile.world_object->type);

                map_tile.world_object = std::move(object);
            }

            map.tiles.push_back(std::move(map_tile));
        }
    }

    return map;
}

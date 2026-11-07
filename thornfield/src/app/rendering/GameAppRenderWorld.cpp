#include "app/GameApp.h"

void GameApp::RenderWorld(){
    for (int x = 0;x < camera.GetVisibleWidth(); x++){
        for (int y = 0;y < camera.GetVisibleHeight(); y++){

            int world_x = camera.GetTileX() + x;
            int world_y = camera.GetTileY() + y;
            if (!farm.IsInBounds(world_x, world_y)) {continue;}

            const Tile& current_tile = farm.GetTile(world_x, world_y);
            SDL_FRect rect = {
                static_cast<float>(world_viewport_x + tile_size * x),
                static_cast<float>(world_viewport_y + tile_size * y),
                static_cast<float>(tile_size),
                static_cast<float>(tile_size)
            };

            switch(current_tile.type){
                case (TileType::Grass):
                    SDL_RenderTexture(renderer,grass_texture,nullptr,&rect);
                    break;
                case (TileType::Soil):
                    SDL_RenderTexture(renderer,soil_texture,nullptr,&rect);
                    break;
                case(TileType::Water):
                    SDL_RenderTexture(renderer,water_texture,nullptr,&rect);
                    break;
                case(TileType::Stone):
                    SDL_RenderTexture(renderer,stone_texture,nullptr,&rect);
                    break;
            }

            //Plant growth rendering
            if (current_tile.crop.has_value()){
                switch(current_tile.crop->GetGrowthStage()){
                    case (GrowthStage::Seed):
                        SDL_RenderTexture(renderer,wheat_seed_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Sprout):
                        SDL_RenderTexture(renderer,wheat_sprout_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Growing):
                        SDL_RenderTexture(renderer,wheat_growing_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Mature):
                        SDL_RenderTexture(renderer,wheat_mature_texture,nullptr,&rect);
                        break;
                }
            }
            //Render World Objects
            if (current_tile.world_object.has_value()){
                switch(current_tile.world_object->type){
                    case(WorldObjectType::Tree):
                        SDL_RenderTexture(renderer,tree_texture,nullptr,&rect);
                        break;
                }
            }
            if (debug_overlay_enabled) {
                SDL_SetRenderDrawColor(renderer, 170, 70, 70, 255);
                if (farm.IsWalkable(world_x, world_y)) {
                    SDL_SetRenderDrawColor(renderer, 95, 76, 55, 255);
                }

                SDL_RenderRect(renderer, &rect);

                std::string debug_location = "(" + std::to_string(world_x) + "," + std::to_string(world_y) + ")";
                DrawText(debug_location,rect.x + 3,rect.y + 3,debug_font);
            }
        }
    }
}
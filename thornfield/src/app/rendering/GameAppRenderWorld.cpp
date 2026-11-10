#include "app/GameApp.h"

void GameApp::RenderWorld(){

    auto is_path = [&](int x, int y){
        if (!farm.IsInBounds(x,y)){return false;}

        const Tile& tile = farm.GetTile(x,y);

        if (tile.type == TileType::Path){return true;}

        if (tile.world_object.has_value()){
            if (tile.world_object->type == WorldObjectType::Bridge){return true;}
        }

        return false;
    };

    auto is_fence = [&](int x, int y){
        if (!farm.IsInBounds(x,y)){return false;}

        const Tile& tile = farm.GetTile(x,y);

        if (!tile.world_object.has_value()){return false;}

        return tile.world_object->type == WorldObjectType::Fence;
    };

    for (int x = 0;x < camera.GetVisibleWidth();x++){
        for (int y = 0;y < camera.GetVisibleHeight();y++){

            int world_x = camera.GetTileX() + x;
            int world_y = camera.GetTileY() + y;
            if (!farm.IsInBounds(world_x,world_y)){continue;}

            const Tile& current_tile = farm.GetTile(world_x,world_y);

            SDL_FRect rect = {
                static_cast<float>(world_viewport_x + tile_size * x),
                static_cast<float>(world_viewport_y + tile_size * y),
                static_cast<float>(tile_size),
                static_cast<float>(tile_size)
            };

            switch(current_tile.type){
                case(TileType::Grass):
                    SDL_RenderTexture(renderer,grass_texture,nullptr,&rect);
                    break;

                case(TileType::Soil):
                    SDL_RenderTexture(renderer,soil_texture,nullptr,&rect);
                    break;

                case(TileType::Water):
                    SDL_RenderTexture(renderer,water_texture,nullptr,&rect);
                    break;

                case(TileType::Stone):
                    SDL_RenderTexture(renderer,stone_texture,nullptr,&rect);
                    break;

                case(TileType::Path): {
                    bool up = is_path(world_x,world_y - 1);
                    bool right = is_path(world_x + 1,world_y);
                    bool down = is_path(world_x,world_y + 1);
                    bool left = is_path(world_x - 1,world_y);

                    int connections = up + right + down + left;

                    SDL_Texture* selected_path_texture = path_horizontal_texture;
                    double angle = 0.0;

                    if (connections == 4){
                        selected_path_texture = path_cross_texture;
                    }
                    else if (connections == 3){
                        selected_path_texture = path_t_texture;

                        if (!down){angle = 0.0;}
                        else if (!left){angle = 90.0;}
                        else if (!up){angle = 180.0;}
                        else if (!right){angle = 270.0;}
                    }
                    else if (connections == 2){
                        if (left && right){
                            selected_path_texture = path_horizontal_texture;
                        }
                        else if (up && down){
                            selected_path_texture = path_vertical_texture;
                        }
                        else{
                            selected_path_texture = path_corner_texture;

                            if (up && right){angle = 0.0;}
                            else if (right && down){angle = 90.0;}
                            else if (down && left){angle = 180.0;}
                            else if (left && up){angle = 270.0;}
                        }
                    }
                    else if (connections == 1){
                        if (left || right){
                            selected_path_texture = path_horizontal_texture;
                        }
                        else{
                            selected_path_texture = path_vertical_texture;
                        }
                    }

                    SDL_RenderTextureRotated(
                        renderer,
                        selected_path_texture,
                        nullptr,
                        &rect,
                        angle,
                        nullptr,
                        SDL_FLIP_NONE
                    );

                    break;
                }
            }

            //Plant growth rendering
            if (current_tile.crop.has_value()){
                switch(current_tile.crop->GetGrowthStage()){
                    case(GrowthStage::Seed):
                        SDL_RenderTexture(renderer,wheat_seed_texture,nullptr,&rect);
                        break;

                    case(GrowthStage::Sprout):
                        SDL_RenderTexture(renderer,wheat_sprout_texture,nullptr,&rect);
                        break;

                    case(GrowthStage::Growing):
                        SDL_RenderTexture(renderer,wheat_growing_texture,nullptr,&rect);
                        break;

                    case(GrowthStage::Mature):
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

                    case(WorldObjectType::Fence): {
                        bool up = is_fence(world_x,world_y - 1);
                        bool right = is_fence(world_x + 1,world_y);
                        bool down = is_fence(world_x,world_y + 1);
                        bool left = is_fence(world_x - 1,world_y);

                        int connections = up + right + down + left;

                        SDL_Texture* selected_fence_texture = fence_horizontal_texture;
                        double angle = 0.0;

                        if (connections == 4){
                            selected_fence_texture = fence_cross_texture;
                        }
                        else if (connections == 3){
                            selected_fence_texture = fence_t_texture;

                            if (!up){angle = 0.0;}
                            else if (!right){angle = 90.0;}
                            else if (!down){angle = 180.0;}
                            else if (!left){angle = 270.0;}
                        }
                        else if (connections == 2){
                            if (left && right){
                                selected_fence_texture = fence_horizontal_texture;
                            }
                            else if (up && down){
                                selected_fence_texture = fence_vertical_texture;
                            }
                            else{
                                selected_fence_texture = fence_corner_texture;

                                if (up && right){angle = 0.0;}
                                else if (right && down){angle = 90.0;}
                                else if (down && left){angle = 180.0;}
                                else if (left && up){angle = 270.0;}
                            }
                        }
                        else if (connections == 1){
                            if (left || right){
                                selected_fence_texture = fence_horizontal_texture;
                            }
                            else{
                                selected_fence_texture = fence_vertical_texture;
                            }
                        }

                        SDL_RenderTextureRotated(
                            renderer,
                            selected_fence_texture,
                            nullptr,
                            &rect,
                            angle,
                            nullptr,
                            SDL_FLIP_NONE
                        );

                        break;
                    }

                    case(WorldObjectType::Bridge):
                        SDL_RenderTexture(renderer,bridge_texture,nullptr,&rect);
                        break;

                    case(WorldObjectType::House):
                        SDL_RenderTexture(renderer,house_texture,nullptr,&rect);
                        break;

                    case(WorldObjectType::Rock):
                        SDL_RenderTexture(renderer,rock_texture,nullptr,&rect);
                        break;

                    case(WorldObjectType::Flower):
                        SDL_RenderTexture(renderer,flower_texture,nullptr,&rect);
                        break;

                    case(WorldObjectType::Sign):
                        SDL_RenderTexture(renderer,sign_texture,nullptr,&rect);
                        break;
                }
            }

            if (debug_overlay_enabled){
                SDL_SetRenderDrawColor(renderer,170,70,70,255);

                if (farm.IsWalkable(world_x,world_y)){
                    SDL_SetRenderDrawColor(renderer,95,76,55,255);
                }

                SDL_RenderRect(renderer,&rect);

                std::string debug_location =
                    "(" +
                    std::to_string(world_x) +
                    "," +
                    std::to_string(world_y) +
                    ")";

                DrawText(debug_location,rect.x + 3,rect.y + 3,debug_font);
            }
        }
    }
}
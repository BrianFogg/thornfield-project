#include "app/GameApp.h"

void GameApp::RenderWorld(){

    auto is_fence = [&](int x, int y){
        if (!farm.IsInBounds(x,y)){return false;}

        const Tile& tile = farm.GetTile(x,y);

        if (!tile.world_object.has_value()){return false;}

        return tile.world_object->type == WorldObjectType::Fence;
    };

    //Terrain Rendering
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
                    SDL_RenderTexture(renderer,path_texture,nullptr,&rect);
                    break;
                }
            }
        }
    }

    //Crop Rendering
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

            if (current_tile.crop.has_value()){
                switch(current_tile.crop->GetGrowthStage()){
                    case(GrowthStage::Seed):
                        switch (current_tile.crop->GetType()){
                            case (CropType::Wheat):{
                                SDL_RenderTexture(renderer,wheat_seed_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Carrot):{
                                SDL_RenderTexture(renderer,carrot_seed_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Corn):{
                                SDL_RenderTexture(renderer,corn_seed_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Potato):{
                                SDL_RenderTexture(renderer,potato_seed_texture,nullptr,&rect);
                                break;
                            }
                        }
                        break;

                    case(GrowthStage::Sprout):
                        switch (current_tile.crop->GetType()){
                            case (CropType::Wheat):{
                                SDL_RenderTexture(renderer,wheat_sprout_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Carrot):{
                                SDL_RenderTexture(renderer,carrot_sprout_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Corn):{
                                SDL_RenderTexture(renderer,corn_sprout_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Potato):{
                                SDL_RenderTexture(renderer,potato_sprout_texture,nullptr,&rect);
                                break;
                            }
                        }
                        break;

                    case(GrowthStage::Growing):
                        switch (current_tile.crop->GetType()){
                            case (CropType::Wheat):{
                                SDL_RenderTexture(renderer,wheat_growing_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Carrot):{
                                SDL_RenderTexture(renderer,carrot_growing_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Corn):{
                                SDL_RenderTexture(renderer,corn_growing_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Potato):{
                                SDL_RenderTexture(renderer,potato_growing_texture,nullptr,&rect);
                                break;
                            }
                        }
                        break;

                    case(GrowthStage::Mature):
                        switch (current_tile.crop->GetType()){
                            case (CropType::Wheat):{
                                SDL_RenderTexture(renderer,wheat_mature_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Carrot):{
                                SDL_RenderTexture(renderer,carrot_mature_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Corn):{
                                SDL_RenderTexture(renderer,corn_mature_texture,nullptr,&rect);
                                break;
                            }
                            case (CropType::Potato):{
                                SDL_RenderTexture(renderer,potato_mature_texture,nullptr,&rect);
                                break;
                            }
                        }
                        break;
                }
            }
        }
    }

    //Render World Objects
    constexpr int object_margin = 6;

    for (int y = -object_margin; y < camera.GetVisibleHeight() + object_margin;y++){
        for (int x = -object_margin; x < camera.GetVisibleWidth() + object_margin; x++){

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

            if (current_tile.world_object.has_value()){
                switch(current_tile.world_object->type){
                    case(WorldObjectType::Tree):
                        RenderWorldObjectTexture(tree_texture,rect,-0.25f,-1.0f);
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
                        if (current_tile.world_object->local_x == 0 && current_tile.world_object->local_y == 0){
                            RenderWorldObjectTexture(house_texture,rect,0.0f,-1.0f);
                        }
                        break;

                    case(WorldObjectType::Rock):
                        RenderWorldObjectTexture(rock_texture,rect,0.0f,0.0f);
                        break;

                    case(WorldObjectType::Flower):
                        SDL_RenderTexture(renderer,flower_texture,nullptr,&rect);
                        break;

                    case(WorldObjectType::Sign):
                        SDL_RenderTexture(renderer,sign_texture,nullptr,&rect);
                        break;
                }
            }
        }
        int world_y = camera.GetTileY() + y;

        if (world_y == peasant.GetGridY()){
            RenderPeasant();
        }
    }

    //Render Debug 
    for (int x = 0;x < camera.GetVisibleWidth();x++){
        for (int y = 0;y < camera.GetVisibleHeight();y++){

            int world_x = camera.GetTileX() + x;
            int world_y = camera.GetTileY() + y;
            if (!farm.IsInBounds(world_x,world_y)){continue;}

            SDL_FRect rect = {
                static_cast<float>(world_viewport_x + tile_size * x),
                static_cast<float>(world_viewport_y + tile_size * y),
                static_cast<float>(tile_size),
                static_cast<float>(tile_size)
            };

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

void GameApp::RenderWorldObjectTexture(SDL_Texture* texture,const SDL_FRect& rectangle, float x_offset,float y_offset){
    float texture_width = 0.0f;
    float texture_height = 0.0f;

    if (!texture){return;}

    if (!SDL_GetTextureSize(texture,&texture_width,&texture_height)){return;}

    float visual_width_tiles = texture_width / asset_pixels_per_tile;
    float visual_height_tiles = texture_height / asset_pixels_per_tile;

    float screen_width = visual_width_tiles * tile_size;
    float screen_height = visual_height_tiles * tile_size;

    float destination_x = rectangle.x + (x_offset * tile_size);
    float destination_y = rectangle.y + (y_offset * tile_size);

    SDL_FRect rect = {
        destination_x,
        destination_y,
        screen_width,
        screen_height
    };

    SDL_RenderTexture(renderer,texture,nullptr,&rect);
}
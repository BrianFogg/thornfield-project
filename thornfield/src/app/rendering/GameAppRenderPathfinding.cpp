#include "app/GameApp.h"

void GameApp::RenderPathfinding(){
    //Debug rectangle overlay
    if (debug_overlay_enabled && path_step_index > 0) {
        for (int i = 0; i < path_step_index; i++) {
            const GridPosition& step = pathfinding_result.path[i];

            bool visible_x = step.x >= camera.GetTileX() && step.x < camera.GetTileX() + camera.GetVisibleWidth();
            bool visible_y = step.y >= camera.GetTileY() && step.y < camera.GetTileY() + camera.GetVisibleHeight();

            if (!visible_x || !visible_y) {continue;}

            float screen_x = world_viewport_x + (step.x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (step.y - camera.GetTileY()) * tile_size;

            SDL_FRect walked_rect = {screen_x + 12.0f,screen_y + 12.0f,tile_size - 24.0f,tile_size - 24.0f};
            SDL_SetRenderDrawColor(renderer, 255, 60, 60, 255);
            SDL_RenderRect(renderer, &walked_rect);
        }
    }

    if (debug_overlay_enabled) {
        for (const GridPosition& visited : pathfinding_result.visited) {
            bool visible_x = visited.x >= camera.GetTileX() && visited.x < camera.GetTileX() + camera.GetVisibleWidth();
            bool visible_y = visited.y >= camera.GetTileY() && visited.y < camera.GetTileY() + camera.GetVisibleHeight();

            if (!visible_x || !visible_y) {continue;}

            float screen_x = world_viewport_x + (visited.x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (visited.y - camera.GetTileY()) * tile_size;

            SDL_FRect visited_rect = {screen_x + 8.0f,screen_y + 8.0f,tile_size - 16.0f,tile_size - 16.0f};

            SDL_SetRenderDrawColor(renderer, 210, 150, 70, 255);
            SDL_RenderRect(renderer, &visited_rect);
        }
    }

    //Pathfinding rectangle outline
    if (path_step_index > 0) {
        for (size_t i = static_cast<size_t>(path_step_index);i < pathfinding_result.path.size();i++) {
            const GridPosition& step = pathfinding_result.path[i];

            bool visible_x = step.x >= camera.GetTileX() && step.x < camera.GetTileX() + camera.GetVisibleWidth();
            bool visible_y =step.y >= camera.GetTileY() && step.y < camera.GetTileY() + camera.GetVisibleHeight();

            if (!visible_x || !visible_y) {continue;}

            float screen_x = world_viewport_x + (step.x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (step.y - camera.GetTileY()) * tile_size;

            SDL_FRect rect = {screen_x,screen_y,tile_size,tile_size};
            SDL_SetRenderDrawColor(renderer, 90, 170, 220, 255);
            SDL_RenderRect(renderer, &rect);
        }
    }

    //Destination flag
    if (active_goal){
        bool visible_x = active_goal.value().x >= camera.GetTileX() && active_goal.value().x < camera.GetTileX() + camera.GetVisibleWidth();
        bool visible_y = active_goal.value().y >= camera.GetTileY() && active_goal.value().y < camera.GetTileY() + camera.GetVisibleHeight();

        if (visible_x && visible_y) {
            float screen_x = world_viewport_x + (active_goal.value().x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (active_goal.value().y - camera.GetTileY()) * tile_size;
            SDL_FRect flag_destination = {screen_x,screen_y,tile_size,tile_size};
            
            SDL_RenderTexture(renderer,destination_flag_texture,nullptr,&flag_destination);
        }
    }
}
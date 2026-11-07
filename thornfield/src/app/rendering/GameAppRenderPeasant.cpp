#include "app/GameApp.h"

void GameApp::RenderPeasant(){
    // Draw peasant
    float screen_x = world_viewport_x + (peasant.GetGridX() - camera.GetTileX()) * tile_size;
    float screen_y = world_viewport_y + (peasant.GetGridY() - camera.GetTileY()) * tile_size;

    SDL_FRect peasant_destination = {screen_x,screen_y,tile_size,tile_size};
    SDL_FRect peasant_source = {static_cast<float>(peasant_animation_frame) * 64.0f,0.0f,64.0f,64.0f};

    switch (peasant.GetDirection()) {
        case Direction::Down:
            peasant_source.y = 0.0f;
            break;
        case Direction::Left:
            peasant_source.y = 64.0f;
            break;
        case Direction::Right:
            peasant_source.y = 128.0f;
            break;
        case Direction::Up:
            peasant_source.y = 192.0f;
            break;
    }

    SDL_RenderTexture(renderer,peasant_texture,&peasant_source,&peasant_destination);
}
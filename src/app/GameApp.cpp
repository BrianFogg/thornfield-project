#include <SDL3/SDL.h>
#include "GameApp.h"
#include <cmath>

GameApp::GameApp(int window_width,int window_height){
    GameApp::window_width = window_width;
    GameApp::window_height = window_height;
}

GameApp::~GameApp(){
    if (crate_texture) {
        SDL_DestroyTexture(crate_texture);
        crate_texture = nullptr;
    }
    if (grass_texture) {
        SDL_DestroyTexture(grass_texture);
        grass_texture = nullptr;
    }
    if (player_walk_down_texture) {
        SDL_DestroyTexture(player_walk_down_texture);
        player_walk_down_texture = nullptr;
    }
    if (player_walk_up_texture) {
        SDL_DestroyTexture(player_walk_up_texture);
        player_walk_up_texture = nullptr;
    }
    if (player_walk_left_texture) {
        SDL_DestroyTexture(player_walk_left_texture);
        player_walk_left_texture = nullptr;
    }
    if (player_walk_right_texture) {
        SDL_DestroyTexture(player_walk_right_texture);
        player_walk_right_texture = nullptr;
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}

bool GameApp::Initialize(){
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Couldn't create sub systems: %s", SDL_GetError());
        return false;
    }

    GameApp::window = SDL_CreateWindow("Brine & Beyond", GameApp::window_width, GameApp::window_height, 0);
    if (!GameApp::window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return false;
    }

    GameApp::renderer = SDL_CreateRenderer(window,nullptr);
    if (!GameApp::renderer) {
        SDL_Log("Couldn't create renderer: %s", SDL_GetError());
        return false;
    }

    bool isIslandLoaded = island.LoadFromFile("data/islands/big_foot_island.json");
    if (!isIslandLoaded){return false;}
    
    // Set player starting position from island JSON
    player.SetX(island.GetPlayerSpawnX());
    player.SetY(island.GetPlayerSpawnY());

    grass_texture = LoadTexture(island.GetTerrainPath().c_str());
    if (!grass_texture) {return false;}

    player_walk_down_texture = LoadTexture("assets/sprites/player/arc_walk_down_sheet.png");
    if (!player_walk_down_texture) {return false;}

    player_walk_up_texture = LoadTexture("assets/sprites/player/arc_walk_up_sheet.png");
    if (!player_walk_up_texture) {return false;}

    player_walk_left_texture = LoadTexture("assets/sprites/player/arc_walk_left_sheet.png");
    if (!player_walk_left_texture) {return false;}

    player_walk_right_texture = LoadTexture("assets/sprites/player/arc_walk_right_sheet.png");
    if (!player_walk_right_texture) {return false;}

    crate_texture = LoadTexture("assets/items/crate.png");
    if (!crate_texture) {return false;}

    return true;
}

void GameApp::Running(){
    Uint64 previous_tick = SDL_GetTicksNS();
    while (running){
        Uint64 current_tick = SDL_GetTicksNS();
        Uint64 elapsed_tick = current_tick - previous_tick;
        float delta_time = elapsed_tick / 1000000000.0;
        previous_tick = current_tick;
        
        GameApp::ProcessEvents();
        GameApp::Update(delta_time);
        GameApp::Render();
    }
}

void GameApp::ProcessEvents(){
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            GameApp::Quit();
        }
    }
}

void GameApp::Render(){
    SDL_SetRenderDrawColor(renderer, 15,15, 15, 255);
    SDL_RenderClear(renderer);

    //Render grass world
    float tile_size = static_cast<float>(island.GetTileSize());
    for (int tile_y = 0; tile_y < island.GetWorldHeight(); tile_y += island.GetTileSize()) {
        for (int tile_x = 0; tile_x < island.GetWorldWidth(); tile_x += island.GetTileSize()) {
            SDL_FRect grass_destination{tile_x - camera.GetX(),tile_y - camera.GetY(),tile_size,tile_size};
            SDL_RenderTexture(renderer, grass_texture, nullptr, &grass_destination);
        }
    }

    //Render Objects
    const std::vector<WorldObject>& objects = island.GetObjects();
    for (std::size_t o = 0; o < objects.size();o++){
        const WorldObject& object = objects.at(o);
        SDL_FRect object_destination{
            object.x - camera.GetX(),
            object.y - camera.GetY(),
            object.width,
            object.height
        };
        if (object.type == "crate"){
            SDL_RenderTexture(renderer, crate_texture, nullptr, &object_destination);
        }
    }

    //Render Player
    SDL_FRect sprite_rectangle{0, 0, 64, 64};
    if (player.IsMoving()){
        sprite_rectangle = {64.0f * player.GetAnimationFrame(), 0, 64, 64};
    }
    SDL_FRect player_destination{player.GetX() - camera.GetX(), player.GetY() - camera.GetY(), player.GetWidth(), player.GetHeight()};
    switch(player.GetDirection()){
        case Direction::Down:
                SDL_RenderTexture(renderer,player_walk_down_texture,&sprite_rectangle,&player_destination);
                break;
            case Direction::Up:
                SDL_RenderTexture(renderer,player_walk_up_texture,&sprite_rectangle,&player_destination);
                break;
            case Direction::Left:
                SDL_RenderTexture(renderer,player_walk_left_texture,&sprite_rectangle,&player_destination);
                break;
            case Direction::Right:
                SDL_RenderTexture(renderer,player_walk_right_texture,&sprite_rectangle,&player_destination);
                break;
    }

    SDL_RenderPresent(renderer);
}

void GameApp::Update(float delta_time){

    const bool* keyboard_state = SDL_GetKeyboardState(nullptr);

    float direction_x = 0;
    float direction_y = 0;
    float starting_x = player.GetX();
    float starting_y = player.GetY();

    if (keyboard_state[SDL_SCANCODE_W]) {direction_y = -1;player.SetDirection(Direction::Up);}
    if (keyboard_state[SDL_SCANCODE_S]) {direction_y = 1;player.SetDirection(Direction::Down);}
    if (keyboard_state[SDL_SCANCODE_A]) {direction_x = -1;player.SetDirection(Direction::Left);}
    if (keyboard_state[SDL_SCANCODE_D]) {direction_x = 1;player.SetDirection(Direction::Right);}

    float length = std::sqrt(((direction_x * direction_x) + (direction_y * direction_y)));
    if (length > 0){
        direction_x = direction_x / length;
        direction_y = direction_y / length;
    }

    // Horizontal movement
    float previous_x = player.GetX();
    player.MoveX(direction_x, delta_time);
    if (CheckWorldObjectCollision()) {player.SetX(previous_x);}

    // Vertical movement
    float previous_y = player.GetY();
    player.MoveY(direction_y, delta_time);
    if (CheckWorldObjectCollision()) {player.SetY(previous_y);}

    //Player Edge Check
    player.ClampToWorld(island.GetWorldWidth(),island.GetWorldHeight());

    //Move Camera
    camera.Follow(
        player.GetX() + player.GetWidth() / 2.0f,
        player.GetY() + player.GetHeight() / 2.0f,
        island.GetWorldWidth(),
        island.GetWorldHeight(),
        static_cast<float>(window_width),
        static_cast<float>(window_height)
    );

    //Animation iterator
    player.SetMoving(starting_x != player.GetX() || starting_y != player.GetY());
    player.UpdateAnimation(delta_time);

}

void GameApp::Quit(){
    running = false;
}

//Check Object Collision
bool GameApp::CheckWorldObjectCollision(){
    const std::vector<WorldObject>& objects = island.GetObjects();
    for (std::size_t o = 0; o < objects.size();o++){
        const WorldObject& object = objects.at(o);
        if (!object.collidable){continue;}
        if (player.GetX() < object.x + object.width &&
            player.GetX() + player.GetWidth() > object.x &&
            player.GetY() < object.y + object.height &&
            player.GetY() + player.GetHeight() > object.y) 
                {return true;}
    }
    return false;
};

SDL_Texture* GameApp::LoadTexture(const char* path){
    SDL_Surface* sdl_surface = SDL_LoadSurface(path);
    if (!sdl_surface) {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
        return nullptr;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer,sdl_surface);
    SDL_DestroySurface(sdl_surface);
    if (!texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return nullptr;
    }
    return texture;
}
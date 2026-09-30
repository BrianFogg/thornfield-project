#include <SDL3/SDL.h>
#include "GameApp.h"
#include <cmath>

GameApp::GameApp(int window_width,int window_height){
    GameApp::window_width = window_width;
    GameApp::window_height = window_height;
}

GameApp::~GameApp(){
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

    SDL_Surface* sdl_surface = SDL_LoadSurface("assets/sprites/player/arc_walk_down_sheet.png");
    if (!sdl_surface) {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
        return false;
    }

    GameApp::player_walk_down_texture = SDL_CreateTextureFromSurface(renderer,sdl_surface);
    SDL_DestroySurface(sdl_surface);
    if (!GameApp::player_walk_down_texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return false;
    }

    sdl_surface = SDL_LoadSurface("assets/sprites/player/arc_walk_up_sheet.png");
    if (!sdl_surface) {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
        return false;
    }

    GameApp::player_walk_up_texture = SDL_CreateTextureFromSurface(renderer,sdl_surface);
    SDL_DestroySurface(sdl_surface);
    if (!GameApp::player_walk_up_texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return false;
    }

    sdl_surface = SDL_LoadSurface("assets/sprites/player/arc_walk_left_sheet.png");
    if (!sdl_surface) {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
        return false;
    }

    GameApp::player_walk_left_texture = SDL_CreateTextureFromSurface(renderer,sdl_surface);
    SDL_DestroySurface(sdl_surface);
    if (!GameApp::player_walk_left_texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return false;
    }

    sdl_surface = SDL_LoadSurface("assets/sprites/player/arc_walk_right_sheet.png");
    if (!sdl_surface) {
        SDL_Log("Couldn't create surface: %s", SDL_GetError());
        return false;
    }

    GameApp::player_walk_right_texture = SDL_CreateTextureFromSurface(renderer,sdl_surface);
    SDL_DestroySurface(sdl_surface);
    if (!GameApp::player_walk_right_texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return false;
    }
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

    SDL_FRect obstacle_destination{obstacle.x - camera_x, obstacle.y- camera_y, obstacle.width, obstacle.height};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &obstacle_destination);

    SDL_FRect sprite_rectangle{0, 0, 64, 64};
    if (player.IsMoving()){
        sprite_rectangle = {64.0f * player.GetAnimationFrame(), 0, 64, 64};
    }
    SDL_FRect player_destination{player.GetX() - camera_x, player.GetY() - camera_y, player.GetWidth(), player.GetHeight()};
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
    player.SetX(player.GetX() + direction_x * player.GetSpeed() * delta_time);
    if (Check_Obstacle_Overlap()) {player.SetX(previous_x);}

    // Vertical movement
    float previous_y = player.GetY();
    player.SetY(player.GetY()+direction_y * player.GetSpeed() * delta_time);
    if (Check_Obstacle_Overlap()) {player.SetY(previous_y);}

    //Player Edge Check
    if (player.GetX() < 0) {player.SetX(0);}
    if (player.GetY() < 0) {player.SetY(0);}
    if (player.GetX() + player.GetWidth() > world_width){player.SetX(world_width - player.GetWidth());}
    if (player.GetY() + player.GetHeight() > world_height){player.SetY(world_height - player.GetHeight());}

    //Move Camera
    camera_x = (player.GetX() + player.GetWidth() / 2.0f) - window_width / 2.0f;
    camera_y = (player.GetY() + player.GetHeight() / 2.0f) - window_height / 2.0f;
    if (camera_x < 0) {camera_x = 0;}
    if (camera_y < 0) {camera_y = 0;}
    if (camera_x >= world_width - window_width){camera_x = world_width - window_width;}
    if (camera_y >= world_height - window_height){camera_y = world_height - window_height;}

    //Animation iterator
    player.SetMoving(starting_x != player.GetX() || starting_y != player.GetY());
    if (player.IsMoving()){
        player.SetAnimationTimer(player.GetAnimationTimer() + delta_time);
        if (player.GetAnimationTimer() >= player.GetAnimationFrameDuration()){
            player.SetAnimationFrame(player.GetAnimationFrame() + 1);
            player.SetAnimationTimer(0);
            if (player.GetAnimationFrame() == 4){
                player.SetAnimationFrame(0);
            }
        }
    }else{
        player.SetAnimationFrame(0);
        player.SetAnimationTimer(0);
    }

}

void GameApp::Quit(){
    running = false;
}

//Obstacle Check
bool GameApp::Check_Obstacle_Overlap(){
    if (player.GetX() < obstacle.x + obstacle.width &&
        player.GetX() + player.GetWidth() > obstacle.x &&
        player.GetY() < obstacle.y + obstacle.height &&
        player.GetY() + player.GetHeight() > obstacle.y) 
            {return true;}
    return false;
};
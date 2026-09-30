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
    if (player_is_moving){
        sprite_rectangle = {64.0f * current_animation_frame, 0, 64, 64};
    }
    SDL_FRect player_destination{player_x - camera_x, player_y - camera_y, player_width, player_height};
    switch(player_direction){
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
    float starting_x = player_x;
    float starting_y = player_y;

    if (keyboard_state[SDL_SCANCODE_W]) {direction_y = -1;player_direction=Direction::Up;}
    if (keyboard_state[SDL_SCANCODE_S]) {direction_y = 1;player_direction=Direction::Down;}
    if (keyboard_state[SDL_SCANCODE_A]) {direction_x = -1;player_direction=Direction::Left;}
    if (keyboard_state[SDL_SCANCODE_D]) {direction_x = 1;player_direction=Direction::Right;}

    float length = std::sqrt(((direction_x * direction_x) + (direction_y * direction_y)));
    if (length > 0){
        direction_x = direction_x / length;
        direction_y = direction_y / length;
    }

    // Horizontal movement
    float previous_x = player_x;
    player_x += direction_x * player_speed * delta_time;
    if (Check_Obstacle_Overlap()) {player_x = previous_x;}

    // Vertical movement
    float previous_y = player_y;
    player_y += direction_y * player_speed * delta_time;
    if (Check_Obstacle_Overlap()) {player_y = previous_y;}

    //Player Edge Check
    if (player_x < 0) {player_x = 0;}
    if (player_y < 0) {player_y = 0;}
    if (player_x + player_width > world_width){player_x = world_width - player_width;}
    if (player_y + player_height > world_height){player_y = world_height - player_height;}

    //Move Camera
    camera_x = (player_x + player_width / 2.0f) - window_width / 2.0f;
    camera_y = (player_y + player_height / 2.0f) - window_height / 2.0f;
    if (camera_x < 0) {camera_x = 0;}
    if (camera_y < 0) {camera_y = 0;}
    if (camera_x >= world_width - window_width){camera_x = world_width - window_width;}
    if (camera_y >= world_height - window_height){camera_y = world_height - window_height;}

    //Animation iterator
    player_is_moving = starting_x != player_x || starting_y != player_y;
    if (player_is_moving){
        animation_timer += delta_time;
        if (animation_timer >= animation_frame_duration){
            current_animation_frame+=1;
            animation_timer = 0;
            if (current_animation_frame == 4){
                current_animation_frame = 0;
            }
        }
    }else{
        current_animation_frame = 0;
        animation_timer = 0;
    }

}

void GameApp::Quit(){
    running = false;
}

//Obstacle Check
bool GameApp::Check_Obstacle_Overlap(){
    if (player_x < obstacle.x + obstacle.width &&
        player_x + player_width > obstacle.x &&
        player_y < obstacle.y + obstacle.height &&
        player_y + player_height > obstacle.y) 
            {return true;}
    return false;
};
#pragma once
#include <SDL3/SDL.h>
#include "Player.h"
#include "Camera.h"
#include "../world/Island.h"

class GameApp{
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;

    SDL_Texture* player_walk_down_texture = nullptr;
    SDL_Texture* player_walk_up_texture = nullptr;
    SDL_Texture* player_walk_left_texture = nullptr;
    SDL_Texture* player_walk_right_texture = nullptr;

    SDL_Texture* grass_texture = nullptr;
    SDL_Texture* crate_texture = nullptr;

    Player player;
    Camera camera;
    Island island;

    SDL_Texture* LoadTexture(const char* path);

public:
    GameApp(int window_width,int window_height);
    ~GameApp();
    bool Initialize();
    void Running();
    void Render();
    void Update(float delta_time);
    void ProcessEvents();
    void Quit();
    bool CheckWorldObjectCollision();
};
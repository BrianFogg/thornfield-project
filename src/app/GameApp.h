#pragma once
#include <SDL3/SDL.h>
#include "Player.h"
#include "Camera.h"

struct Obstacle{
        float x = 0.0f;
        float y = 0.0f;
        float width = 64.0f;
        float height = 64.0f;
    };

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

    Obstacle obstacle{300.0f,200.0f};

    float world_width = 2000.0f;
    float world_height = 1500.0f;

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
    bool Check_Obstacle_Overlap();
};
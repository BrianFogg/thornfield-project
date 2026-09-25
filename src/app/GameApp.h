#pragma once
#include <SDL3/SDL.h>

class GameApp{
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* player_texture = nullptr;
    bool running = true;

    float player_x = 100.0f;
    float player_y = 100.0f;
    float player_width = 50.0f;
    float player_height = 50.0f;
    float player_speed = 200.0f;

public:
    GameApp(int window_width,int window_height);
    ~GameApp();
    bool Initialize();
    void Running();
    void Render();
    void Update(float delta_time);
    void ProcessEvents();
    void Quit();
};
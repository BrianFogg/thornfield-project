#pragma once
#include <SDL3/SDL.h>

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
    SDL_Texture* player_texture = nullptr;
    bool running = true;

    float player_x = 100.0f;
    float player_y = 100.0f;
    float player_width = 64.0f;
    float player_height = 64.0f;
    float player_speed = 200.0f;

    Obstacle obstacle{300.0f,200.0f};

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
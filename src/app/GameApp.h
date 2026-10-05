#pragma once

#include <SDL3/SDL.h>
#include "world/Farm.h"

class GameApp {
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;

    Farm farm;

public:
    GameApp(int window_width, int window_height);
    ~GameApp();

    bool Initialize();
    void Running();
    void Render();
    void Update(float delta_time);
    void ProcessEvents();
    void Quit();
};

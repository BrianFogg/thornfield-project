#pragma once
#include <SDL3/SDL.h>

class GameApp{
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;
public:
    GameApp(int window_width,int window_height);
    ~GameApp();
    bool Initialize();
    void Running();
    void Render();
    void Quit();
};
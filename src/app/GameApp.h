#pragma once

class GameApp{
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
public:
    GameApp(int window_width,int window_height);
    ~GameApp();
    bool Initialize();
    void Running();
    void Quit();
};
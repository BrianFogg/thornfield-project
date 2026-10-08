#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

#include "world/Farm.h"
#include "simulation/Peasant.h"
#include "simulation/GameTime.h"

class GameApp {
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;

    TTF_Font* font = nullptr;

    int sidebar_x = 690;
    int season_offset_x = 180;
    int line_spacing = 30;
    int panel_padding = 20;

    Farm farm;
    Peasant peasant;
    GameTime game_time;

    void DrawText(const std::string& text, float x, float y);
    void DrawPanel(float x, float y, float width, float height);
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

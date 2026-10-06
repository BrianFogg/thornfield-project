#include "GameApp.h"

GameApp::GameApp(int window_width, int window_height)
    : window_width(window_width), window_height(window_height) {
}

GameApp::~GameApp() {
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

bool GameApp::Initialize() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return false;
    }

    window = SDL_CreateWindow("Thornfield", window_width, window_height, 0);
    if (!window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_Log("Couldn't create renderer: %s", SDL_GetError());
        return false;
    }

    return true;
}

void GameApp::Running() {
    Uint64 previous_tick = SDL_GetTicksNS();

    while (running) {
        const Uint64 current_tick = SDL_GetTicksNS();
        const Uint64 elapsed_tick = current_tick - previous_tick;
        const float delta_time = static_cast<float>(elapsed_tick) / 1000000000.0f;
        previous_tick = current_tick;

        ProcessEvents();
        Update(delta_time);
        Render();
    }
}

void GameApp::ProcessEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            Quit();
        }
    }
}

void GameApp::Update(float delta_time) {
    (void)delta_time;
}

void GameApp::Render() {
    constexpr float tile_size = 32.0f;
    SDL_SetRenderDrawColor(renderer, 24, 31, 24, 255); //Background
    SDL_RenderClear(renderer);

    int x = farm.GetWidth();
    int y = farm.GetHeight();

    for (int i = 0;i < x; i++){
        for (int j = 0;j < y; j++){
            const Tile& current_tile = farm.GetTile(i, j);
            SDL_FRect rect = {tile_size * i,tile_size * j,tile_size,tile_size};
            SDL_SetRenderDrawColor(renderer, 15, 16, 4, 255);
            SDL_RenderFillRect(renderer,&rect);
        }
    }
    SDL_RenderPresent(renderer);
}

void GameApp::Quit() {
    running = false;
}

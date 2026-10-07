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
        if (event.type == SDL_EVENT_QUIT) {Quit();continue;}
        if (event.type != SDL_EVENT_KEY_DOWN){continue;}

        if (!event.key.repeat){
            switch (event.key.scancode){
                case(SDL_SCANCODE_LEFT):
                    peasant.TryMove(-1, 0, farm);
                    break;
                case(SDL_SCANCODE_RIGHT):
                    peasant.TryMove( 1, 0, farm);
                    break;
                case(SDL_SCANCODE_UP):
                    peasant.TryMove( 0,-1, farm);
                    break;
                case(SDL_SCANCODE_DOWN):
                    peasant.TryMove( 0, 1, farm);
                    break;
            }
        }
    }
}

void GameApp::Update(float delta_time) {
    game_time.Update(delta_time);
    SDL_Log("Day: %d", game_time.GetDay());
}

void GameApp::Render() {
    constexpr float tile_size = 32.0f;
    SDL_SetRenderDrawColor(renderer, 24, 31, 24, 255); //Background
    SDL_RenderClear(renderer);

    int farm_width = farm.GetWidth();
    int farm_height = farm.GetHeight();

    for (int x = 0;x < farm_width; x++){
        for (int y = 0;y < farm_height; y++){
            const Tile& current_tile = farm.GetTile(x, y);
            SDL_FRect rect = {tile_size * x,tile_size * y,tile_size,tile_size};

            switch(current_tile.type){
                case (TileType::Grass):
                    SDL_SetRenderDrawColor(renderer, 70, 120, 60, 255);
                    break;
                case (TileType::Soil):
                    SDL_SetRenderDrawColor(renderer, 120, 80, 45, 255);
                    break;
                case(TileType::Water):
                    SDL_SetRenderDrawColor(renderer, 50, 100, 180, 255);
                    break;
                case(TileType::Stone):
                    SDL_SetRenderDrawColor(renderer, 110, 110, 110, 255);
                    break;
            }
            SDL_RenderFillRect(renderer,&rect);
        }
    }


    //draw peasant
    float screen_x = peasant.GetGridX() * tile_size;
    float screen_y = peasant.GetGridY() * tile_size;
     SDL_FRect peasant_rectangle = {screen_x,screen_y,20.0f,20.0f};
     SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
     SDL_RenderFillRect(renderer,&peasant_rectangle);

    //Present new screen
    SDL_RenderPresent(renderer);
}

void GameApp::Quit() {
    running = false;
}

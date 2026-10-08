#include <string>

#include "GameApp.h"

GameApp::GameApp(int window_width, int window_height)
    : window_width(window_width), window_height(window_height) {
}

GameApp::~GameApp() {

    if (font){
        TTF_CloseFont(font);
        font = nullptr;
    }

    TTF_Quit();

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

    if (!TTF_Init()) {
        SDL_Log("SDL TTF could not be initialized: %s", SDL_GetError());
        return false;
    }

    font = TTF_OpenFont("assets/fonts/PixelifySans.ttf",24.0f);
    if (!font){
        SDL_Log("SDL font could not be loaded: %s", SDL_GetError());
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
                case(SDL_SCANCODE_T):
                    peasant.TillCurrentTile(farm);
                    break;
                case(SDL_SCANCODE_P):
                    peasant.PlantCurrentTile(farm,CropType::Wheat);
                    break;
                case(SDL_SCANCODE_H):
                    peasant.HarvestCurrentTile(farm);
                    break;
            }
        }
    }
}

void GameApp::Update(float delta_time) {
    int days_advanced = game_time.Update(delta_time);
    if (days_advanced > 0){
        farm.AdvanceCrops(days_advanced);
    }
}

void GameApp::Render() {
    constexpr float tile_size = 64.0f;
    SDL_SetRenderDrawColor(renderer, 24, 31, 24, 255); //Background
    SDL_RenderClear(renderer);

    int farm_width = farm.GetWidth();
    int farm_height = farm.GetHeight();

    for (int x = 0;x < farm_width; x++){
        for (int y = 0;y < farm_height; y++){
            const Tile& current_tile = farm.GetTile(x, y);
            SDL_FRect rect = {tile_size * x,tile_size * y,tile_size,tile_size};
            SDL_FRect plant_rect = {tile_size * x,tile_size * y,25,25};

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

            //Plant growth rendering
            if (current_tile.crop.has_value()){
                switch(current_tile.crop->GetGrowthStage()){
                    case (GrowthStage::Seed):
                        SDL_SetRenderDrawColor(renderer, 150, 110, 60, 255);
                        break;
                    case (GrowthStage::Sprout):
                        SDL_SetRenderDrawColor(renderer, 110, 180, 70, 255);
                        break;
                    case (GrowthStage::Growing):
                        SDL_SetRenderDrawColor(renderer, 60, 150, 55, 255);
                        break;
                    case (GrowthStage::Mature):
                        SDL_SetRenderDrawColor(renderer, 220, 185, 70, 255);
                        break;
                }
                SDL_RenderFillRect(renderer,&plant_rect);
            }
        }
    }


    //Draw peasant
    float screen_x = peasant.GetGridX() * tile_size;
    float screen_y = peasant.GetGridY() * tile_size;
    SDL_FRect peasant_rectangle = {screen_x,screen_y,50.0f,50.0f};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer,&peasant_rectangle);

    //Adding Text
    std::string title = "THORNFIELD";
    std::string day_text = "Day: " + std::to_string(game_time.GetDay());
    std::string season_text = std::string(SeasonToString(game_time.GetSeason()));

    std::string inventory_text = "INVENTORY";
    std::string wheat_text = "Wheat: " + std::to_string(peasant.GetWheatCount());

    std::string tile_text = "CURRENT TILE";
    std::string position_text = "Position: " + std::to_string(peasant.GetGridX()) + " , " +  std::to_string(peasant.GetGridY());
    const Tile& current_tile = farm.GetTile(peasant.GetGridX(), peasant.GetGridY());
    std::string terrain_text = std::string("Terrain: ") + TileTypeToString(current_tile.type);

    std::string crop_text = "Crop: None";
    std::string growth_text = "Growth: None";
    if (current_tile.crop.has_value()) {
        crop_text = std::string("Crop: ") + CropTypeToString(current_tile.crop->GetType());
        growth_text = std::string("Growth: ") + GrowthStageToString(current_tile.crop->GetGrowthStage());
    }

    std::string farming_text = "FARMING";
    std::string till_text = "T Till";
    std::string plant_text = "P Plant";
    std::string harvest_text = "H Harvest";

    //Draw Text
    int text_x = sidebar_x + panel_padding;

    DrawPanel(sidebar_x, 10, 400, 80);
    DrawText(title, text_x, 20);
    DrawText(day_text, text_x, 55);
    DrawText(season_text, text_x + season_offset_x, 55);

    DrawPanel(sidebar_x, 100, 400, 75);
    DrawText(inventory_text, text_x, 110);
    DrawText(wheat_text, text_x, 140);

    DrawPanel(sidebar_x, 185, 400, 155);
    DrawText(tile_text, text_x, 195);
    DrawText(position_text, text_x, 225);
    DrawText(terrain_text, text_x, 255);
    DrawText(crop_text, text_x, 285);
    DrawText(growth_text, text_x, 315);

    DrawPanel(sidebar_x, 350, 400, 125);
    DrawText(farming_text, text_x, 360);
    DrawText(till_text, text_x, 390);
    DrawText(plant_text, text_x, 420);
    DrawText(harvest_text, text_x, 450);

    //Present new screen
    SDL_RenderPresent(renderer);
}

void GameApp::Quit() {
    running = false;
}

void GameApp::DrawText(const std::string& text, float x, float y){
    SDL_Color color {255, 255, 255, 255};

    SDL_Surface* surface = TTF_RenderText_Blended(font,text.c_str(),text.size(),color);
    if (!surface){
        SDL_Log("Create text surface failed: %s", SDL_GetError());
        return;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer,surface);
    if (!texture){
        SDL_Log("Create text texture failed: %s", SDL_GetError());
        SDL_DestroySurface(surface);
        return;
    }

    SDL_FRect destination = {
        x,
        y,
        static_cast<float>(surface->w),
        static_cast<float>(surface->h)
    };

    if (!SDL_RenderTexture(renderer,texture,nullptr,&destination)){
        SDL_Log("Rendering texture has failed: %s", SDL_GetError());
        SDL_DestroyTexture(texture);
        SDL_DestroySurface(surface);
        return;
    }

    SDL_DestroyTexture(texture);
    SDL_DestroySurface(surface);
}

void GameApp::DrawPanel(float x, float y, float width, float height){
    SDL_FRect panel_rect = {x, y, width, height};

    // fill
    SDL_SetRenderDrawColor(renderer, 45, 37, 30, 255);
    SDL_RenderFillRect(renderer, &panel_rect);

    // border
    SDL_SetRenderDrawColor(renderer, 95, 76, 55, 255);
    SDL_RenderRect(renderer, &panel_rect);
}
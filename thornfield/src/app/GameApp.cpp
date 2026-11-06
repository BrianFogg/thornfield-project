#include <string>

#include "GameApp.h"
#include "world/MapLoader.h"

#include "pathfinding/GridPosition.h"
#include "pathfinding/PathfindingResult.h"
#include "pathfinding/AStar.h"

#include "simulation/agent/ApplyAgentAction.h"
#include "simulation/agent/BuildAgentObservation.h"

GameApp::GameApp(int window_width, int window_height)
    : window_width(window_width), window_height(window_height), camera(10, 8) {
        UpdateLayout();
        telemetry_publisher.Start();
}

GameApp::~GameApp() {

    telemetry_publisher.Stop();
    control_server.Stop();

    if (destination_flag_texture){
        SDL_DestroyTexture(destination_flag_texture);
        destination_flag_texture = nullptr;
    }

    if (wheat_icon){
        SDL_DestroyTexture(wheat_icon);
        wheat_icon = nullptr;
    }

    if (tile_icon){
        SDL_DestroyTexture(tile_icon);
        tile_icon = nullptr;
    }

    if (hoe_icon){
        SDL_DestroyTexture(hoe_icon);
        hoe_icon = nullptr;
    }

    if (spring_icon){
        SDL_DestroyTexture(spring_icon);
        spring_icon = nullptr;
    }

    if (summer_icon){
        SDL_DestroyTexture(summer_icon);
        summer_icon = nullptr;
    }

    if (autumn_icon){
        SDL_DestroyTexture(autumn_icon);
        autumn_icon = nullptr;
    }

    if (winter_icon){
        SDL_DestroyTexture(winter_icon);
        winter_icon = nullptr;
    }

    if (peasant_texture){
        SDL_DestroyTexture(peasant_texture);
        peasant_texture = nullptr;
    }

    if (wheat_mature_texture){
        SDL_DestroyTexture(wheat_mature_texture);
        wheat_mature_texture = nullptr;
    }

    if (wheat_growing_texture){
        SDL_DestroyTexture(wheat_growing_texture);
        wheat_growing_texture = nullptr;
    }

    if (wheat_sprout_texture){
        SDL_DestroyTexture(wheat_sprout_texture);
        wheat_sprout_texture = nullptr;
    }

    if (wheat_seed_texture){
        SDL_DestroyTexture(wheat_seed_texture);
        wheat_seed_texture = nullptr;
    }

    if (tree_texture){
        SDL_DestroyTexture(tree_texture);
        tree_texture = nullptr;
    }

    if (grass_texture){
        SDL_DestroyTexture(grass_texture);
        grass_texture = nullptr;
    }

    if (soil_texture){
        SDL_DestroyTexture(soil_texture);
        soil_texture = nullptr;
    }

    if (water_texture){
        SDL_DestroyTexture(water_texture);
        water_texture = nullptr;
    }

    if (stone_texture){
        SDL_DestroyTexture(stone_texture);
        stone_texture = nullptr;
    }

    if (font){
        TTF_CloseFont(font);
        font = nullptr;
    }

    if (debug_font){
        TTF_CloseFont(debug_font);
        debug_font = nullptr;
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

    window = SDL_CreateWindow("Thornfield", window_width, window_height, SDL_WINDOW_RESIZABLE);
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

    debug_font = TTF_OpenFont("assets/fonts/PixelifySans.ttf",14.0f);
    if (!debug_font){
        SDL_Log("SDL debug font could not be loaded: %s", SDL_GetError());
        return false;
    }

    font = TTF_OpenFont("assets/fonts/PixelifySans.ttf",24.0f);
    if (!font){
        SDL_Log("SDL font could not be loaded: %s", SDL_GetError());
        return false;
    }

    grass_texture = LoadTexture("assets/tiles/grass_64.png");
    if (!grass_texture) {return false;}

    soil_texture = LoadTexture("assets/tiles/soil_64.png");
    if (!soil_texture) {return false;}

    water_texture = LoadTexture("assets/tiles/water_64.png");
    if (!water_texture) {return false;}

    stone_texture = LoadTexture("assets/tiles/stone_64.png");
    if (!stone_texture) {return false;}

    tree_texture = LoadTexture("assets/objects/tree_64.png");
    if (!tree_texture) {return false;}

    wheat_seed_texture = LoadTexture("assets/crops/wheat_seed_64.png");
    if (!wheat_seed_texture) {return false;}

    wheat_sprout_texture = LoadTexture("assets/crops/wheat_sprout_64.png");
    if (!wheat_sprout_texture) {return false;}

    wheat_growing_texture = LoadTexture("assets/crops/wheat_growing_64.png");
    if (!wheat_growing_texture) {return false;}

    wheat_mature_texture = LoadTexture("assets/crops/wheat_mature_64.png");
    if (!wheat_mature_texture) {return false;}

    peasant_texture = LoadTexture("assets/characters/peasant_walk_4x4.png");
    if (!peasant_texture) {return false;}

    wheat_icon = LoadTexture("assets/ui/wheat_icon_32.png");
    if (!wheat_icon) {return false;}

    tile_icon = LoadTexture("assets/ui/tile_icon_32.png");
    if (!tile_icon) {return false;}

    hoe_icon = LoadTexture("assets/ui/hoe_icon_32.png");
    if (!hoe_icon) {return false;}

    spring_icon = LoadTexture("assets/ui/spring_icon_32.png");
    if (!spring_icon) {return false;}

    summer_icon = LoadTexture("assets/ui/summer_icon_32.png");
    if (!summer_icon) {return false;}

    autumn_icon = LoadTexture("assets/ui/autumn_icon_32.png");
    if (!autumn_icon) {return false;}

    winter_icon = LoadTexture("assets/ui/winter_icon_32.png");
    if (!winter_icon) {return false;}

    destination_flag_texture = LoadTexture("assets/ui/destination_flag_64.png");
    if (!destination_flag_texture) {return false;}

    LoadedMap map = LoadFromFile("data/maps/thornfield_farm.map");

    farm = map.farm;
    peasant.SetGridPosition(map.spawn_x,map.spawn_y);

    previous_peasant_grid_x = peasant.GetGridX();
    previous_peasant_grid_y = peasant.GetGridY();

    control_server.Start();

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

        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
            if (event.button.button == SDL_BUTTON_LEFT) {
                bool inside_viewport =
                    event.button.x >= world_viewport_x &&
                    event.button.x < world_viewport_x + world_viewport_width &&
                    event.button.y >= world_viewport_y &&
                    event.button.y < world_viewport_y + world_viewport_height;

                if (!inside_viewport){continue;}

                int screen_tile_x = static_cast<int>((event.button.x - world_viewport_x) / tile_size);
                int screen_tile_y = static_cast<int>((event.button.y - world_viewport_y) / tile_size);

                bool visible_x = screen_tile_x >= 0 && screen_tile_x < camera.GetVisibleWidth();
                bool visible_y = screen_tile_y >= 0 && screen_tile_y < camera.GetVisibleHeight();

                if (visible_x && visible_y) {
                    int world_x = camera.GetTileX() + screen_tile_x;
                    int world_y = camera.GetTileY() + screen_tile_y;

                    if (!farm.IsWalkable(world_x, world_y)) {continue;}

                    active_goal = GridPosition{world_x,world_y};
                    GridPosition start = {peasant.GetGridX(),peasant.GetGridY()};
                    pathfinding_result = RunAStar(farm, start, active_goal.value());
                    path_step_timer = 0.0f;
                    if (pathfinding_result.found && pathfinding_result.path.size() > 1) {
                        path_step_index = 1;
                    } else {
                        path_step_index = 0;
                    }
                }
            }
            continue;
        }

        if (event.type == SDL_EVENT_WINDOW_RESIZED) {
            window_width = event.window.data1;
            window_height = event.window.data2;
            UpdateLayout();
            continue;
        }

        if (event.type != SDL_EVENT_KEY_DOWN){continue;}

        if (!event.key.repeat){
            switch (event.key.scancode){
                case(SDL_SCANCODE_LEFT): {
                    path_step_index = 0;
                    path_step_timer = 0.0f;
                    pathfinding_result = PathfindingResult{};
                    active_goal.reset();

                    AgentAction action = {AgentActionType::Move,-1,0};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_RIGHT): {
                    path_step_index = 0;
                    path_step_timer = 0.0f;
                    pathfinding_result = PathfindingResult{};
                    active_goal.reset();

                    AgentAction action = {AgentActionType::Move,1,0};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_UP): {
                    path_step_index = 0;
                    path_step_timer = 0.0f;
                    pathfinding_result = PathfindingResult{};
                    active_goal.reset();

                    AgentAction action = {AgentActionType::Move,0,-1};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_DOWN): {
                    path_step_index = 0;
                    path_step_timer = 0.0f;
                    pathfinding_result = PathfindingResult{};
                    active_goal.reset();

                    AgentAction action = {AgentActionType::Move,0,1};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_T): {
                    AgentAction action = {AgentActionType::Till,0,0};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_P): {
                    AgentAction action = {AgentActionType::Plant,0,0,CropType::Wheat};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_H): {
                    AgentAction action = {AgentActionType::Harvest,0,0};
                    ApplyAgentAction(peasant,farm,action);
                    break;
                }
                case(SDL_SCANCODE_F1): {
                    debug_overlay_enabled = !debug_overlay_enabled;
                    break;
                }
            }
        }
    }
}

void GameApp::Update(float delta_time) {
    ProcessControlRequests();

    int days_advanced = game_time.Update(delta_time);

    if (days_advanced > 0) {
        farm.AdvanceCrops(days_advanced);
    }

    //Path walking
    if (path_step_index > 0 && static_cast<size_t>(path_step_index) < pathfinding_result.path.size()){

        path_step_timer+=delta_time;
        if (path_step_timer >= path_step_interval){
            GridPosition next_tile = pathfinding_result.path[path_step_index];

            int dx = next_tile.x - peasant.GetGridX();
            int dy = next_tile.y - peasant.GetGridY();

            AgentAction action = {AgentActionType::Move,dx,dy};
            bool moved = ApplyAgentAction(peasant,farm,action);

            if (moved) {
                path_step_index += 1;

                if (static_cast<size_t>(path_step_index) >= pathfinding_result.path.size()) {
                    path_step_index = 0;
                }
            } else {
                path_step_index = 0;
            }

            path_step_timer = 0.0f;
        }
    }

    //Animation and camera
    int current_x = peasant.GetGridX();
    int current_y = peasant.GetGridY();

    int desired_camera_x = current_x - camera.GetVisibleWidth() / 2;
    int desired_camera_y = current_y - camera.GetVisibleHeight() / 2;
    camera.SetPosition(desired_camera_x,desired_camera_y,farm.GetWidth(),farm.GetHeight());

    if (current_x != previous_peasant_grid_x ||
        current_y != previous_peasant_grid_y) {

        peasant_walk_animation_active = true;
        peasant_animation_frame = 0;
        peasant_animation_timer = 0.0f;

        previous_peasant_grid_x = current_x;
        previous_peasant_grid_y = current_y;
    }

    if (peasant_walk_animation_active) {
        peasant_animation_timer += delta_time;

        if (peasant_animation_timer >= peasant_frame_duration) {
            peasant_animation_timer -= peasant_frame_duration;
            peasant_animation_frame++;

            if (peasant_animation_frame >= 4) {
                peasant_animation_frame = 0;
                peasant_animation_timer = 0.0f;
                peasant_walk_animation_active = false;
            }
        }
    }

    //Telemetry
    telemetry_timer+=delta_time;
    if (telemetry_timer >= telemetry_interval){
        TelemetrySnapshot snapshot = BuildTelemetrySnapshot();
        telemetry_publisher.Publish(snapshot);
        telemetry_timer = 0.0f;
    }
}

void GameApp::Render() {
    SDL_SetRenderDrawColor(renderer, 24, 31, 24, 255); //Background
    SDL_RenderClear(renderer);

    for (int x = 0;x < camera.GetVisibleWidth(); x++){
        for (int y = 0;y < camera.GetVisibleHeight(); y++){

            int world_x = camera.GetTileX() + x;
            int world_y = camera.GetTileY() + y;
            if (!farm.IsInBounds(world_x, world_y)) {continue;}

            const Tile& current_tile = farm.GetTile(world_x, world_y);
            SDL_FRect rect = {
                static_cast<float>(world_viewport_x + tile_size * x),
                static_cast<float>(world_viewport_y + tile_size * y),
                static_cast<float>(tile_size),
                static_cast<float>(tile_size)
            };

            switch(current_tile.type){
                case (TileType::Grass):
                    SDL_RenderTexture(renderer,grass_texture,nullptr,&rect);
                    break;
                case (TileType::Soil):
                    SDL_RenderTexture(renderer,soil_texture,nullptr,&rect);
                    break;
                case(TileType::Water):
                    SDL_RenderTexture(renderer,water_texture,nullptr,&rect);
                    break;
                case(TileType::Stone):
                    SDL_RenderTexture(renderer,stone_texture,nullptr,&rect);
                    break;
            }

            //Plant growth rendering
            if (current_tile.crop.has_value()){
                switch(current_tile.crop->GetGrowthStage()){
                    case (GrowthStage::Seed):
                        SDL_RenderTexture(renderer,wheat_seed_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Sprout):
                        SDL_RenderTexture(renderer,wheat_sprout_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Growing):
                        SDL_RenderTexture(renderer,wheat_growing_texture,nullptr,&rect);
                        break;
                    case (GrowthStage::Mature):
                        SDL_RenderTexture(renderer,wheat_mature_texture,nullptr,&rect);
                        break;
                }
            }
            //Render World Objects
            if (current_tile.world_object.has_value()){
                switch(current_tile.world_object->type){
                    case(WorldObjectType::Tree):
                        SDL_RenderTexture(renderer,tree_texture,nullptr,&rect);
                        break;
                }
            }
            if (debug_overlay_enabled) {
                SDL_SetRenderDrawColor(renderer, 170, 70, 70, 255);
                if (farm.IsWalkable(world_x, world_y)) {
                    SDL_SetRenderDrawColor(renderer, 95, 76, 55, 255);
                }

                SDL_RenderRect(renderer, &rect);

                std::string debug_location = "(" + std::to_string(world_x) + "," + std::to_string(world_y) + ")";
                DrawText(debug_location,rect.x + 3,rect.y + 3,debug_font);
            }
        }
    }
        //Debug rectangle overlay
        if (debug_overlay_enabled && path_step_index > 0) {
            for (int i = 0; i < path_step_index; i++) {
                const GridPosition& step = pathfinding_result.path[i];

                bool visible_x = step.x >= camera.GetTileX() && step.x < camera.GetTileX() + camera.GetVisibleWidth();
                bool visible_y = step.y >= camera.GetTileY() && step.y < camera.GetTileY() + camera.GetVisibleHeight();

                if (!visible_x || !visible_y) {continue;}

                float screen_x = world_viewport_x + (step.x - camera.GetTileX()) * tile_size;
                float screen_y = world_viewport_y + (step.y - camera.GetTileY()) * tile_size;

                SDL_FRect walked_rect = {screen_x + 12.0f,screen_y + 12.0f,tile_size - 24.0f,tile_size - 24.0f};
                SDL_SetRenderDrawColor(renderer, 255, 60, 60, 255);
                SDL_RenderRect(renderer, &walked_rect);
            }
        }
    if (debug_overlay_enabled) {
        for (const GridPosition& visited : pathfinding_result.visited) {
            bool visible_x = visited.x >= camera.GetTileX() && visited.x < camera.GetTileX() + camera.GetVisibleWidth();
            bool visible_y = visited.y >= camera.GetTileY() && visited.y < camera.GetTileY() + camera.GetVisibleHeight();

            if (!visible_x || !visible_y) {continue;}

            float screen_x = world_viewport_x + (visited.x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (visited.y - camera.GetTileY()) * tile_size;

            SDL_FRect visited_rect = {screen_x + 8.0f,screen_y + 8.0f,tile_size - 16.0f,tile_size - 16.0f};

            SDL_SetRenderDrawColor(renderer, 210, 150, 70, 255);
            SDL_RenderRect(renderer, &visited_rect);
        }
    }

    //Pathfinding rectangle outline
    if (path_step_index > 0) {
        for (size_t i = static_cast<size_t>(path_step_index);i < pathfinding_result.path.size();i++) {
            const GridPosition& step = pathfinding_result.path[i];

            bool visible_x = step.x >= camera.GetTileX() && step.x < camera.GetTileX() + camera.GetVisibleWidth();
            bool visible_y =step.y >= camera.GetTileY() && step.y < camera.GetTileY() + camera.GetVisibleHeight();

            if (!visible_x || !visible_y) {continue;}

            float screen_x = world_viewport_x + (step.x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (step.y - camera.GetTileY()) * tile_size;

            SDL_FRect rect = {screen_x,screen_y,tile_size,tile_size};
            SDL_SetRenderDrawColor(renderer, 90, 170, 220, 255);
            SDL_RenderRect(renderer, &rect);
        }
    }

    //Destination flag
    if (active_goal){
        bool visible_x = active_goal.value().x >= camera.GetTileX() && active_goal.value().x < camera.GetTileX() + camera.GetVisibleWidth();
        bool visible_y = active_goal.value().y >= camera.GetTileY() && active_goal.value().y < camera.GetTileY() + camera.GetVisibleHeight();

        if (visible_x && visible_y) {
            float screen_x = world_viewport_x + (active_goal.value().x - camera.GetTileX()) * tile_size;
            float screen_y = world_viewport_y + (active_goal.value().y - camera.GetTileY()) * tile_size;
            SDL_FRect flag_destination = {screen_x,screen_y,tile_size,tile_size};
            
            SDL_RenderTexture(renderer,destination_flag_texture,nullptr,&flag_destination);
        }
    }

    // Draw peasant
    float screen_x = world_viewport_x + (peasant.GetGridX() - camera.GetTileX()) * tile_size;
    float screen_y = world_viewport_y + (peasant.GetGridY() - camera.GetTileY()) * tile_size;

    SDL_FRect peasant_destination = {screen_x,screen_y,tile_size,tile_size};
    SDL_FRect peasant_source = {static_cast<float>(peasant_animation_frame) * 64.0f,0.0f,64.0f,64.0f};

    switch (peasant.GetDirection()) {
        case Direction::Down:
            peasant_source.y = 0.0f;
            break;
        case Direction::Left:
            peasant_source.y = 64.0f;
            break;
        case Direction::Right:
            peasant_source.y = 128.0f;
            break;
        case Direction::Up:
            peasant_source.y = 192.0f;
            break;
    }

    SDL_RenderTexture(renderer,peasant_texture,&peasant_source,&peasant_destination);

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

    SDL_Texture* current_season_icon = nullptr;
    switch (game_time.GetSeason()) {
        case Season::Spring:
            current_season_icon = spring_icon;
            break;

        case Season::Summer:
            current_season_icon = summer_icon;
            break;

        case Season::Autumn:
            current_season_icon = autumn_icon;
            break;

        case Season::Winter:
            current_season_icon = winter_icon;
            break;
    }


    SDL_FRect wheat_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 8),
        32.0f,
        32.0f
    };

    SDL_FRect tile_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 93),
        32.0f,
        32.0f
    };

    SDL_FRect hoe_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 258),
        32.0f,
        32.0f
    };

    //Header
    DrawPanel(0, 0, window_width, top_bar_height);

    DrawText(title, 20, 16, font);
    SDL_SetRenderDrawColor(renderer, 95, 76, 55, 255);
    SDL_RenderLine(renderer, 165, 12, 165, top_bar_height - 12);
    DrawText(day_text, 190, 16, font);
    SDL_RenderLine(renderer, 305, 12, 305, top_bar_height - 12);

    SDL_FRect header_season_icon_rect = {
        330.0f,
        16.0f,
        32.0f,
        32.0f
    };

    SDL_RenderTexture(
        renderer,
        current_season_icon,
        nullptr,
        &header_season_icon_rect
    );

    DrawText(season_text, 375, 16, font);

    SDL_SetRenderDrawColor(renderer, 115, 90, 60, 255);
    SDL_RenderLine(
        renderer,
        0,
        static_cast<float>(top_bar_height - 1),
        static_cast<float>(window_width),
        static_cast<float>(top_bar_height - 1)
    );

    //Side Panel
    DrawPanel(sidebar_x, sidebar_y, sidebar_width, 75);
    SDL_RenderTexture(renderer, wheat_icon, nullptr, &wheat_icon_rect);
    DrawText(inventory_text, text_x + 40, sidebar_y + 10, font);
    DrawText(wheat_text, text_x, sidebar_y + 40, font);

    DrawPanel(sidebar_x, sidebar_y + 85, sidebar_width, 155);
    SDL_RenderTexture(renderer, tile_icon, nullptr, &tile_icon_rect);
    DrawText(tile_text, text_x + 40, sidebar_y + 95, font);
    DrawText(position_text, text_x, sidebar_y + 125, font);
    DrawText(terrain_text, text_x, sidebar_y + 155, font);
    DrawText(crop_text, text_x, sidebar_y + 185, font);
    DrawText(growth_text, text_x, sidebar_y + 215, font);

    DrawPanel(sidebar_x, sidebar_y + 250, sidebar_width, 125);
    SDL_RenderTexture(renderer, hoe_icon, nullptr, &hoe_icon_rect);
    DrawText(farming_text, text_x + 40, sidebar_y + 260, font);
    DrawText(till_text, text_x, sidebar_y + 290, font);
    DrawText(plant_text, text_x, sidebar_y + 320, font);
    DrawText(harvest_text, text_x, sidebar_y + 350, font);

    //Present new screen
    SDL_RenderPresent(renderer);
}

void GameApp::Quit() {
    running = false;
}

void GameApp::DrawText(const std::string& text, float x, float y,TTF_Font* text_font){
    SDL_Color color {255, 255, 255, 255};

    SDL_Surface* surface = TTF_RenderText_Blended(text_font,text.c_str(),text.size(),color);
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

SDL_Texture* GameApp::LoadTexture(const char* path){
    SDL_Texture* texture = IMG_LoadTexture(renderer,path);
    if (!texture) {
        SDL_Log("Couldn't create texture: %s", SDL_GetError());
        return nullptr;
    }
    return texture;
}

TelemetrySnapshot GameApp::BuildTelemetrySnapshot() const {
    TelemetrySnapshot snapshot;

    // Protocol
    snapshot.protocol = "thornfield-telemetry";
    snapshot.version = 1;
    snapshot.type = "snapshot";

    // World
    snapshot.world.width = farm.GetWidth();
    snapshot.world.height = farm.GetHeight();
    snapshot.world.day = game_time.GetDay();
    snapshot.world.season = SeasonToString(game_time.GetSeason());

    // Agent
    TelemetryAgent agent;

    agent.id = 1;
    agent.grid_x = peasant.GetGridX();
    agent.grid_y = peasant.GetGridY();
    agent.wheat = peasant.GetWheatCount();
    agent.controller = "human";

    // Direction
    switch (peasant.GetDirection()) {
        case Direction::Up:
            agent.direction = "Up";
            break;

        case Direction::Down:
            agent.direction = "Down";
            break;

        case Direction::Left:
            agent.direction = "Left";
            break;

        case Direction::Right:
            agent.direction = "Right";
            break;
    }

    // Goal
    if (active_goal.has_value()) {
        agent.goal = TelemetryGoal{
            active_goal->x,
            active_goal->y
        };
    } else {
        agent.goal = std::nullopt;
    }

    // Pathfinding
    agent.pathfinding.algorithm = "astar";
    agent.pathfinding.found = pathfinding_result.found;
    agent.pathfinding.active = path_step_index > 0;

    if (!pathfinding_result.path.empty()) {
        agent.pathfinding.planned_steps =
            static_cast<int>(pathfinding_result.path.size()) - 1;
    } else {
        agent.pathfinding.planned_steps = 0;
    }

    if (path_step_index > 0) {
        agent.pathfinding.remaining_steps =
            static_cast<int>(pathfinding_result.path.size()) - path_step_index;
    } else {
        agent.pathfinding.remaining_steps = 0;
    }

    agent.pathfinding.discovered_count =
        static_cast<int>(pathfinding_result.visited.size());

    snapshot.agents.push_back(agent);

    return snapshot;
}

void GameApp::ProcessControlRequests(){
    ControlRequest request;

    while (control_server.TryPopRequest(request)){
        ControlResponse response;
        response.id = request.id;
        response.version = 1;

        if (request.type == ControlRequestType::Observe){
            response.type = ControlResponseType::Observation;
            response.observation = BuildAgentObservation(farm, peasant, game_time, 1);
        }
        else if (request.type == ControlRequestType::Step){
            if (!request.action.has_value()){
                response.type = ControlResponseType::Error;
                response.error_message = "Step request is missing an action";
            }
            else{
                path_step_index = 0;
                path_step_timer = 0.0f;
                pathfinding_result = PathfindingResult{};
                active_goal.reset();

                bool action_succeeded = ApplyAgentAction(
                    peasant,
                    farm,
                    request.action.value()
                );

                response.type = ControlResponseType::StepResult;
                response.action_succeeded = action_succeeded;
                response.observation = BuildAgentObservation(farm, peasant, game_time, 1);
            }
        }
        else{
            response.type = ControlResponseType::Error;
            response.error_message = "Request type not implemented";
        }

        control_server.SubmitResponse(response);
    }
}

void GameApp::UpdateLayout(){
    sidebar_x = window_width - sidebar_width - sidebar_margin;
    sidebar_y = top_bar_height + sidebar_margin;

    world_viewport_x = 0;
    world_viewport_y = top_bar_height;
    world_viewport_width = sidebar_x;
    world_viewport_height = window_height - top_bar_height;

    int visible_width = world_viewport_width / tile_size;
    int visible_height = world_viewport_height / tile_size;

    if (visible_width < 1){visible_width = 1;}
    if (visible_height < 1){visible_height = 1;}

    camera.SetVisibleSize(visible_width,visible_height);
}
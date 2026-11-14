#include <string>
#include <random>
#include <sstream>
#include <iomanip>
#include <cstdint>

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

        std::random_device rd;
        std::mt19937_64 generator(rd());
        uint64_t random_value = generator();

        std::ostringstream stream;
        stream << std::hex << random_value;
       telemetry_session_id = stream.str();
    }

GameApp::~GameApp() {

    telemetry_publisher.Stop();
    control_server.Stop();

    if (destination_flag_texture){
        SDL_DestroyTexture(destination_flag_texture);
        destination_flag_texture = nullptr;
    }

    if (agent_icon){
        SDL_DestroyTexture(agent_icon);
        agent_icon = nullptr;
    }

    if (event_icon){
        SDL_DestroyTexture(event_icon);
        event_icon = nullptr;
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

    //Wheat textures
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

    //Carrot textures
    if (carrot_seed_texture){
        SDL_DestroyTexture(carrot_seed_texture);
        carrot_seed_texture = nullptr;
    }

    if (carrot_sprout_texture){
        SDL_DestroyTexture(carrot_sprout_texture);
        carrot_sprout_texture = nullptr;
    }

    if (carrot_growing_texture){
        SDL_DestroyTexture(carrot_growing_texture);
        carrot_growing_texture = nullptr;
    }

    if (carrot_mature_texture){
        SDL_DestroyTexture(carrot_mature_texture);
        carrot_mature_texture = nullptr;
    }

    //Potato textures
    if (potato_seed_texture){
        SDL_DestroyTexture(potato_seed_texture);
        potato_seed_texture = nullptr;
    }

    if (potato_sprout_texture){
        SDL_DestroyTexture(potato_sprout_texture);
        potato_sprout_texture = nullptr;
    }

    if (potato_growing_texture){
        SDL_DestroyTexture(potato_growing_texture);
        potato_growing_texture = nullptr;
    }

    if (potato_mature_texture){
        SDL_DestroyTexture(potato_mature_texture);
        potato_mature_texture = nullptr;
    }

    //Corn textures
    if (corn_seed_texture){
        SDL_DestroyTexture(corn_seed_texture);
        corn_seed_texture = nullptr;
    }

    if (corn_sprout_texture){
        SDL_DestroyTexture(corn_sprout_texture);
        corn_sprout_texture = nullptr;
    }

    if (corn_growing_texture){
        SDL_DestroyTexture(corn_growing_texture);
        corn_growing_texture = nullptr;
    }

    if (corn_mature_texture){
        SDL_DestroyTexture(corn_mature_texture);
        corn_mature_texture = nullptr;
    }

    //Crop UI icons
    if (carrot_icon){
        SDL_DestroyTexture(carrot_icon);
        carrot_icon = nullptr;
    }

    if (potato_icon){
        SDL_DestroyTexture(potato_icon);
        potato_icon = nullptr;
    }

    if (corn_icon){
        SDL_DestroyTexture(corn_icon);
        corn_icon = nullptr;
    }

    if (wheat_icon){
        SDL_DestroyTexture(wheat_icon);
        wheat_icon = nullptr;
    }

    if (tree_texture){
        SDL_DestroyTexture(tree_texture);
        tree_texture = nullptr;
    }

    if (path_texture){
        SDL_DestroyTexture(path_texture );
        path_texture = nullptr;
    }

    if (fence_horizontal_texture){
        SDL_DestroyTexture(fence_horizontal_texture);
        fence_horizontal_texture = nullptr;
    }

    if (fence_vertical_texture){
        SDL_DestroyTexture(fence_vertical_texture);
        fence_vertical_texture = nullptr;
    }

    if (fence_corner_texture){
        SDL_DestroyTexture(fence_corner_texture);
        fence_corner_texture = nullptr;
    }

    if (fence_t_texture){
        SDL_DestroyTexture(fence_t_texture);
        fence_t_texture = nullptr;
    }

    if (fence_cross_texture){
        SDL_DestroyTexture(fence_cross_texture);
        fence_cross_texture = nullptr;
    }

    if (bridge_texture){
        SDL_DestroyTexture(bridge_texture);
        bridge_texture = nullptr;
    }

    if (house_texture){
        SDL_DestroyTexture(house_texture);
        house_texture = nullptr;
    }

    if (rock_texture){
        SDL_DestroyTexture(rock_texture);
        rock_texture = nullptr;
    }

    if (flower_texture){
        SDL_DestroyTexture(flower_texture);
        flower_texture = nullptr;
    }

    if (sign_texture){
        SDL_DestroyTexture(sign_texture);
        sign_texture = nullptr;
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

    path_texture  = LoadTexture("assets/objects/path_full_64.png");
    if (!path_texture) {return false;}

    fence_horizontal_texture = LoadTexture("assets/objects/fence_horizontal_64.png");
    if (!fence_horizontal_texture){return false;}

    fence_vertical_texture = LoadTexture("assets/objects/fence_vertical_64.png");
    if (!fence_vertical_texture){return false;}

    fence_corner_texture = LoadTexture("assets/objects/fence_corner_64.png");
    if (!fence_corner_texture){return false;}

    fence_t_texture = LoadTexture("assets/objects/fence_t_64.png");
    if (!fence_t_texture){return false;}

    fence_cross_texture = LoadTexture("assets/objects/fence_cross_64.png");
    if (!fence_cross_texture){return false;}

    bridge_texture = LoadTexture("assets/objects/bridge_64.png");
    if (!bridge_texture) {return false;}

    house_texture = LoadTexture("assets/objects/house_384x256.png");
    if (!house_texture) {return false;}

    rock_texture = LoadTexture("assets/objects/rock_64.png");
    if (!rock_texture) {return false;}

    flower_texture = LoadTexture("assets/objects/flower_64.png");
    if (!flower_texture) {return false;}

    sign_texture = LoadTexture("assets/objects/sign_64.png");
    if (!sign_texture) {return false;}

    tree_texture = LoadTexture("assets/objects/tree_96x128.png");
    if (!tree_texture) {return false;}

    //Wheat textures
    wheat_seed_texture = LoadTexture("assets/crops/wheat_seed_64.png");
    if (!wheat_seed_texture) {return false;}

    wheat_sprout_texture = LoadTexture("assets/crops/wheat_sprout_64.png");
    if (!wheat_sprout_texture) {return false;}

    wheat_growing_texture = LoadTexture("assets/crops/wheat_growing_64.png");
    if (!wheat_growing_texture) {return false;}

    wheat_mature_texture = LoadTexture("assets/crops/wheat_mature_64.png");
    if (!wheat_mature_texture) {return false;}

    //Carrot textures
    carrot_seed_texture = LoadTexture("assets/crops/carrot_seed_64.png");
    if (!carrot_seed_texture) {return false;}

    carrot_sprout_texture = LoadTexture("assets/crops/carrot_sprout_64.png");
    if (!carrot_sprout_texture) {return false;}

    carrot_growing_texture = LoadTexture("assets/crops/carrot_growing_64.png");
    if (!carrot_growing_texture) {return false;}

    carrot_mature_texture = LoadTexture("assets/crops/carrot_mature_64.png");
    if (!carrot_mature_texture) {return false;}

    //Potato textures
    potato_seed_texture = LoadTexture("assets/crops/potato_seed_64.png");
    if (!potato_seed_texture) {return false;}

    potato_sprout_texture = LoadTexture("assets/crops/potato_sprout_64.png");
    if (!potato_sprout_texture) {return false;}

    potato_growing_texture = LoadTexture("assets/crops/potato_growing_64.png");
    if (!potato_growing_texture) {return false;}

    potato_mature_texture = LoadTexture("assets/crops/potato_mature_64.png");
    if (!potato_mature_texture) {return false;}

    //Corn textures
    corn_seed_texture = LoadTexture("assets/crops/corn_seed_64.png");
    if (!corn_seed_texture) {return false;}

    corn_sprout_texture = LoadTexture("assets/crops/corn_sprout_64.png");
    if (!corn_sprout_texture) {return false;}

    corn_growing_texture = LoadTexture("assets/crops/corn_growing_64.png");
    if (!corn_growing_texture) {return false;}

    corn_mature_texture = LoadTexture("assets/crops/corn_mature_64.png");
    if (!corn_mature_texture) {return false;}

    peasant_texture = LoadTexture("assets/characters/peasant_walk_4x4.png");
    if (!peasant_texture) {return false;}

    wheat_icon = LoadTexture("assets/ui/wheat_icon_32.png");
    if (!wheat_icon) {return false;}

    carrot_icon = LoadTexture("assets/ui/carrot_icon_32.png");
    if (!carrot_icon) {return false;}

    potato_icon = LoadTexture("assets/ui/potato_icon_32.png");
    if (!potato_icon) {return false;}

    corn_icon = LoadTexture("assets/ui/corn_icon_32.png");
    if (!corn_icon) {return false;}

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

    agent_icon = LoadTexture("assets/ui/agent_icon_32.png");
    if (!agent_icon) {return false;}

    event_icon = LoadTexture("assets/ui/event_log_icon_32.png");
    if (!event_icon) {return false;}

    destination_flag_texture = LoadTexture("assets/ui/destination_flag_64.png");
    if (!destination_flag_texture) {return false;}

    LoadedMap map = LoadFromFile("data/maps/thornfield_farm.map");

    farm = map.farm;
    peasant.SetGridPosition(map.spawn_x,map.spawn_y);

    previous_peasant_grid_x = peasant.GetGridX();
    previous_peasant_grid_y = peasant.GetGridY();

    control_server.Start();
    AddEvent("Simulation started");

    telemetry_publisher.PublishMap(BuildTelemetryMap(farm));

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

        //Path Finding
        if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && !crop_selection_open){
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
                        AddEvent("Path started: (" + std::to_string(world_x) + "," + std::to_string(world_y) + ")");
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
        if (event.key.repeat){continue;}

        //Crop Selection pop-up
        if (crop_selection_open){
            bool crop_selected = true;

            switch (event.key.scancode){
                case(SDL_SCANCODE_1): {
                    selected_crop_type = CropType::Wheat;
                    break;
                }
                case(SDL_SCANCODE_2): {
                    selected_crop_type = CropType::Carrot;
                    break;
                }
                case(SDL_SCANCODE_3): {
                    selected_crop_type = CropType::Potato;
                    break;
                }
                case(SDL_SCANCODE_4): {
                    selected_crop_type = CropType::Corn;
                    break;
                }
                case(SDL_SCANCODE_ESCAPE): {
                    crop_selection_open = false;
                    crop_selected = false;
                    break;
                }
                default: {
                    crop_selected = false;
                    break;
                }
            }

            if (crop_selected){
                AgentAction action = {AgentActionType::Plant,0,0,selected_crop_type};
                bool succeeded = ApplyAgentAction(peasant,farm,action);

                if (succeeded){
                    std::string event_message = std::string(CropTypeToString(selected_crop_type)) + " planted";
                    AddEvent(event_message);
                    map_dirty = true;
                }
                crop_selection_open = false;
            }
            continue;
        }

        //Normal Gameplay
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
                bool succeeded = ApplyAgentAction(peasant,farm,action);
                if (succeeded){AddEvent("Tile tilled");map_dirty = true;}
                break;
            }
            case(SDL_SCANCODE_P): {
                crop_selection_open = true;
                break;
            }
            case(SDL_SCANCODE_H): {
                const Tile& current_tile = farm.GetTile(peasant.GetGridX(),peasant.GetGridY());

                std::string crop_name = "Crop";
                if (current_tile.crop.has_value()){
                    crop_name = CropTypeToString(current_tile.crop->GetType());
                }

                AgentAction action = {AgentActionType::Harvest,0,0};
                bool succeeded = ApplyAgentAction(peasant,farm,action);

                if (succeeded){
                    AddEvent(crop_name + " harvested");
                    map_dirty = true;
                }
                break;
            }
            case(SDL_SCANCODE_F1): {
                debug_overlay_enabled = !debug_overlay_enabled;
                break;
            }
        }
    }
}


void GameApp::Update(float delta_time) {
    ProcessControlRequests();

    int days_advanced = game_time.Update(delta_time);

    if (days_advanced > 0) {
        farm.AdvanceCrops(days_advanced);
        map_dirty = true;
        AddEvent("Day advanced: " + std::to_string(game_time.GetDay()));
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
                    AddEvent("Path complete");
                }
            } else {
                path_step_index = 0;
                AddEvent("Path interrupted");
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

    //Send map when farm changes
    if (map_dirty){
        telemetry_publisher.PublishMap(BuildTelemetryMap(farm));
        map_dirty = false;
    }
}

void GameApp::Render(){
    SDL_SetRenderDrawColor(renderer,24,31,24,255);
    SDL_RenderClear(renderer);

    //Limit game rendering to the world viewport
    SDL_Rect world_clip = {
        world_viewport_x,
        world_viewport_y,
        world_viewport_width,
        world_viewport_height
    };

    SDL_SetRenderClipRect(renderer,&world_clip);

    //World rendering
    RenderWorld();
    RenderPathfinding();

    //Remove clipping before drawing UI
    SDL_SetRenderClipRect(renderer,nullptr);

    //UI rendering
    RenderTopBar();
    RenderSidebar();

    //Crop Selection Rendering
    if (crop_selection_open){
        RenderCropSelection();
    }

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
    agent.controller = "human";

    //Agent Inventory
    for (const auto& [crop_type, quantity] : peasant.GetInventory()) {
        std::string crop = CropTypeToString(crop_type);
        agent.inventory[crop] = quantity;
    }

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

    snapshot.session_id = telemetry_session_id;
    snapshot.events.assign(event_log.begin(), event_log.end());
    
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

                if (action_succeeded){
                    switch (request.action->type){
                        case AgentActionType::Till:
                        case AgentActionType::Plant:
                        case AgentActionType::Harvest:
                            map_dirty = true;
                            break;

                        default:
                            break;
                    }
                }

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

    int visible_width = (world_viewport_width + tile_size - 1) / tile_size;
    int visible_height = (world_viewport_height + tile_size - 1) / tile_size;

    if (visible_width < 1){visible_width = 1;}
    if (visible_height < 1){visible_height = 1;}

    camera.SetVisibleSize(visible_width,visible_height);
}

void GameApp::AddEvent(const std::string& message){
    event_log.push_back(TelemetryEvent{next_event_sequence++, message});

    if (event_log.size() > max_event_log_entries){
        event_log.pop_front();
    }
}
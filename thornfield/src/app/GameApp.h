#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include <optional>
#include <deque>

#include "world/Farm.h"
#include "simulation/Peasant.h"
#include "simulation/GameTime.h"
#include "Camera.h"

#include "pathfinding/GridPosition.h"
#include "pathfinding/PathfindingResult.h"

#include "telemetry/TelemetryPublisher.h"
#include "control/ControlServer.h"

class GameApp {
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;

    TTF_Font* font = nullptr;
    TTF_Font* debug_font = nullptr;

    SDL_Texture* grass_texture = nullptr;
    SDL_Texture* soil_texture = nullptr;
    SDL_Texture* water_texture = nullptr;
    SDL_Texture* stone_texture = nullptr;
    SDL_Texture* path_texture = nullptr;

    SDL_Texture* fence_horizontal_texture = nullptr;
    SDL_Texture* fence_vertical_texture = nullptr;
    SDL_Texture* fence_corner_texture = nullptr;
    SDL_Texture* fence_t_texture = nullptr;
    SDL_Texture* fence_cross_texture = nullptr;

    SDL_Texture* tree_texture = nullptr;
    SDL_Texture* bridge_texture = nullptr;
    SDL_Texture* house_texture = nullptr;
    SDL_Texture* rock_texture = nullptr;
    SDL_Texture* flower_texture = nullptr;
    SDL_Texture* sign_texture = nullptr;

    SDL_Texture* wheat_seed_texture = nullptr;
    SDL_Texture* wheat_sprout_texture = nullptr;
    SDL_Texture* wheat_growing_texture = nullptr;
    SDL_Texture* wheat_mature_texture = nullptr;

    SDL_Texture* carrot_seed_texture = nullptr;
    SDL_Texture* carrot_sprout_texture = nullptr;
    SDL_Texture* carrot_growing_texture = nullptr;
    SDL_Texture* carrot_mature_texture = nullptr;

    SDL_Texture* potato_seed_texture = nullptr;
    SDL_Texture* potato_sprout_texture = nullptr;
    SDL_Texture* potato_growing_texture = nullptr;
    SDL_Texture* potato_mature_texture = nullptr;

    SDL_Texture* corn_seed_texture = nullptr;
    SDL_Texture* corn_sprout_texture = nullptr;
    SDL_Texture* corn_growing_texture = nullptr;
    SDL_Texture* corn_mature_texture = nullptr;

    SDL_Texture* wheat_icon = nullptr;
    SDL_Texture* carrot_icon = nullptr;
    SDL_Texture* potato_icon = nullptr;
    SDL_Texture* corn_icon = nullptr;

    SDL_Texture* tile_icon = nullptr;
    SDL_Texture* hoe_icon = nullptr;
    SDL_Texture* spring_icon = nullptr;
    SDL_Texture* summer_icon = nullptr;
    SDL_Texture* autumn_icon = nullptr;
    SDL_Texture* winter_icon = nullptr;
    SDL_Texture* agent_icon = nullptr;
    SDL_Texture* event_icon = nullptr;

    SDL_Texture* peasant_texture = nullptr;

    SDL_Texture* destination_flag_texture = nullptr;

    int peasant_animation_frame = 0;
    float peasant_animation_timer = 0.0f;
    float peasant_frame_duration = 0.12f;
    bool peasant_walk_animation_active = false;

    int previous_peasant_grid_x = 0;
    int previous_peasant_grid_y = 0;

    int sidebar_y = 0;
    int sidebar_x = 0;
    int sidebar_width = 400;
    int sidebar_margin = 12;
    int panel_padding = 20;

    float telemetry_timer = 0.0f;
    float telemetry_interval = 0.25f;

    int top_bar_height = 64;

    static constexpr int asset_pixels_per_tile = 64;
    int tile_size = 64;
    int world_viewport_x = 0;
    int world_viewport_y = 0;
    int world_viewport_width = 0;
    int world_viewport_height = 0;

    std::deque<TelemetryEvent> event_log;
    int max_event_log_entries = 6;
    int next_event_sequence = 1;
    std::string telemetry_session_id;

    bool crop_selection_open = false;
    CropType selected_crop_type = CropType::Wheat;

    void AddEvent(const std::string& message);

    Farm farm;
    Peasant peasant;
    GameTime game_time;
    Camera camera;
    TelemetryPublisher telemetry_publisher;

    bool debug_overlay_enabled = false;
    PathfindingResult pathfinding_result;
    std::optional<GridPosition> active_goal;

    int path_step_index = 0;
    float path_step_timer = 0.0f;
    float path_step_interval = 0.20f;
    bool map_dirty = false;

    ControlServer control_server;

    void DrawText(const std::string& text, float x, float y, TTF_Font* text_font);
    void DrawPanel(float x, float y, float width, float height);
    SDL_Texture* LoadTexture(const char* path);
    TelemetrySnapshot BuildTelemetrySnapshot() const;

    void ProcessControlRequests();
    void UpdateLayout();

    void RenderWorld();
    void RenderPathfinding();
    void RenderPeasant();
    void RenderTopBar();
    void RenderSidebar();
    void RenderCropSelection();

    void RenderWorldObjectTexture(SDL_Texture* texture,const SDL_FRect& rectangle, float x_offset,float y_offset);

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

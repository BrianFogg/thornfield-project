#pragma once
#include <SDL3/SDL.h>

struct Obstacle{
        float x = 0.0f;
        float y = 0.0f;
        float width = 64.0f;
        float height = 64.0f;
    };

enum class Direction{
    Down,
    Up,
    Left,
    Right
};

class GameApp{
private:
    int window_width;
    int window_height;
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    bool running = true;

    SDL_Texture* player_walk_down_texture = nullptr;
    SDL_Texture* player_walk_up_texture = nullptr;
    SDL_Texture* player_walk_left_texture = nullptr;
    SDL_Texture* player_walk_right_texture = nullptr;

    float player_x = 100.0f;
    float player_y = 100.0f;
    float player_width = 64.0f;
    float player_height = 64.0f;
    float player_speed = 200.0f;

    int current_animation_frame = 0;
    float animation_timer = 0.0f;
    float animation_frame_duration = 0.12f;
    bool player_is_moving = false;
    Direction player_direction = Direction::Down;

    Obstacle obstacle{300.0f,200.0f};

    float camera_x = 0.0f;
    float camera_y = 0.0f;
    float world_width = 2000.0f;
    float world_height = 1500.0f;

public:
    GameApp(int window_width,int window_height);
    ~GameApp();
    bool Initialize();
    void Running();
    void Render();
    void Update(float delta_time);
    void ProcessEvents();
    void Quit();
    bool Check_Obstacle_Overlap();
};
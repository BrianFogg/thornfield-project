#pragma once

enum class Direction {
    Down,
    Up,
    Left,
    Right
};

class Player {
private:
    float player_speed = 200.0f;
    float width = 64.0f;
    float height = 64.0f;
    float x = 100.0f;
    float y = 100.0f;
    bool player_is_moving = false;
    Direction player_direction = Direction::Down;

    int current_animation_frame = 0;
    float animation_timer = 0.0f;
    float animation_frame_duration = 0.12f;

public:
    Player() = default;

    float GetWidth() const {return width;}
    float GetHeight() const {return height;}
    float GetX() const {return x;}
    float GetY() const {return y;}
    bool IsMoving() const {return player_is_moving;}
    Direction GetDirection() const {return player_direction;}

    int GetAnimationFrame() const {return current_animation_frame;}

    void SetX(float new_x) {x = new_x;}
    void SetY(float new_y) {y = new_y;}
    void SetDirection(Direction new_direction) {player_direction = new_direction;}
    void SetMoving(bool moving) {player_is_moving = moving;}
    void MoveX(float direction_x, float delta_time);
    void MoveY(float direction_y, float delta_time);

    void UpdateAnimation(float delta_time);
    void ClampToWorld(float world_width, float world_height);
};
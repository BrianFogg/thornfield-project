#pragma once

enum class Direction {
    Down,
    Up,
    Left,
    Right
};

class PeasantView {
private:
    float Peasant_speed = 200.0f;
    float width = 64.0f;
    float height = 64.0f;
    float x = 100.0f;
    float y = 100.0f;
    bool Peasant_is_moving = false;
    Direction Peasant_direction = Direction::Down;

    int current_animation_frame = 0;
    float animation_timer = 0.0f;
    float animation_frame_duration = 0.12f;

public:
    PeasantView() = default;

    float GetWidth() const {return width;}
    float GetHeight() const {return height;}
    float GetX() const {return x;}
    float GetY() const {return y;}
    bool IsMoving() const {return Peasant_is_moving;}
    Direction GetDirection() const {return Peasant_direction;}

    int GetAnimationFrame() const {return current_animation_frame;}

    void SetX(float new_x) {x = new_x;}
    void SetY(float new_y) {y = new_y;}
    void SetDirection(Direction new_direction) {Peasant_direction = new_direction;}
    void SetMoving(bool moving) {Peasant_is_moving = moving;}
    void MoveX(float direction_x, float delta_time);
    void MoveY(float direction_y, float delta_time);

    void UpdateAnimation(float delta_time);
    void ClampToWorld(float world_width, float world_height);
};
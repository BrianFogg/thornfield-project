#pragma once

class Camera {
private:
    float camera_x = 0.0f;
    float camera_y = 0.0f;

public:
    Camera() = default;

    float GetX() const { return camera_x; }
    float GetY() const { return camera_y; }

    void Follow(
        float target_center_x,
        float target_center_y,
        float world_width,
        float world_height,
        float viewport_width,
        float viewport_height
    );
};
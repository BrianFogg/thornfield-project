#include "Camera.h"
#include <stdexcept>
#include <algorithm>

Camera::Camera(int visible_width, int visible_height)
    : visible_width(visible_width), visible_height(visible_height) {
        if (visible_width <= 0 || visible_height <= 0) {
            throw std::invalid_argument("Camera dimensions must be positive");
        }
}

void Camera::SetPosition(int new_tile_x, int new_tile_y, int world_width, int world_height){
    int max_x = world_width - visible_width;
    int max_y = world_height - visible_height;

    if (max_x < 0){max_x = 0;}
    if (max_y < 0){max_y = 0;}

    tile_x = std::clamp(new_tile_x, 0, max_x);
    tile_y = std::clamp(new_tile_y, 0, max_y);
}

void Camera::SetVisibleSize(int width, int height){
    if (width <= 0 || height <= 0){
        throw std::invalid_argument("Camera dimensions must be positive");
    }

    visible_width = width;
    visible_height = height;
}
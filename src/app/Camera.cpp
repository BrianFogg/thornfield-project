#include "Camera.h"
#include <algorithm>

void Camera::Follow(
    float target_center_x,
    float target_center_y,
    float world_width,
    float world_height,
    float viewport_width,
    float viewport_height)
{
    camera_x = target_center_x - viewport_width / 2.0f;
    camera_y = target_center_y - viewport_height / 2.0f;

    float max_camera_x = std::max(0.0f, world_width - viewport_width);
    float max_camera_y = std::max(0.0f, world_height - viewport_height);

    camera_x = std::clamp(camera_x, 0.0f, max_camera_x);
    camera_y = std::clamp(camera_y, 0.0f, max_camera_y);
}
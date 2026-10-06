#include "PeasantView.h"

void PeasantView::UpdateAnimation(float delta_time) {
    if (Peasant_is_moving){
        animation_timer +=delta_time;
        if (animation_timer >= animation_frame_duration){
            current_animation_frame +=1;
            animation_timer = 0;
            if (current_animation_frame == 4){
                current_animation_frame = 0;
            }
        }
    }else{
        current_animation_frame = 0;
        animation_timer = 0;
    }
}

void PeasantView::MoveX(float direction_x, float delta_time){
    x += direction_x * Peasant_speed * delta_time;
}

void PeasantView::MoveY(float direction_y, float delta_time){
    y += direction_y * Peasant_speed * delta_time;
}

void PeasantView::ClampToWorld(float world_width, float world_height) {
    if (x < 0) {x=0;}
    if (y < 0) {y=0;}
    if (x + width > world_width){x = world_width - width;}
    if (y + height > world_height){y= world_height-height;}
}
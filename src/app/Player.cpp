#include "Player.h"

void Player::UpdateAnimation(float delta_time) {
    if (player_is_moving){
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

void Player::MoveX(float amount){
    x +=amount;
}

void Player::MoveY(float amount){
    y += amount;
}
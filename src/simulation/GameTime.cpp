#include "GameTime.h"

void GameTime::Update(float delta_time){
    elapsed_time+=delta_time;

    while (elapsed_time >= seconds_per_day){
        elapsed_time-=seconds_per_day;
        current_day+=1;
    }
}
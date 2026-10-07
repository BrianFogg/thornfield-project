#include "GameTime.h"

int GameTime::Update(float delta_time){
    int days_advanced = 0;
    elapsed_time+=delta_time;

    while (elapsed_time >= seconds_per_day){
        elapsed_time-=seconds_per_day;
        current_day+=1;
        days_advanced+=1;
    }
    return days_advanced;
}

int GameTime::GetDayOfSeason() const{
    return ((current_day - 1) % days_per_season)+1;

}

Season GameTime::GetSeason() const{
    int season_block = (current_day - 1) / days_per_season;
    return static_cast<Season>(season_block % 4);
}
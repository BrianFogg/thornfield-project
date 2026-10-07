#pragma once

#include "Season.h"

class GameTime {
private:
    int current_day = 1;
    int days_per_season = 7;

    float elapsed_time = 0.0f;
    float seconds_per_day = 5.0f;

public:
    GameTime() = default;

    void Update(float delta_time);

    int GetDay() const {return current_day;}
    int GetDayOfSeason() const;
    Season GetSeason() const;
};

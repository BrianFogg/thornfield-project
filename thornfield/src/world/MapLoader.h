#pragma once

#include "Farm.h"
#include <string>

struct LoadedMap{
    Farm farm;
    int spawn_x = -1;
    int spawn_y = -1;
};

LoadedMap LoadFromFile(const std::string& path);
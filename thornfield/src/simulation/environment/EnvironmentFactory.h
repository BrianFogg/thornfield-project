#pragma once

#include <string>
#include "simulation/environment/Environment.h"

Environment CreateEnvironmentFromMap(
    const std::string& map_path,
    int observation_radius
);
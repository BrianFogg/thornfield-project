#pragma once

#include <string>
#include "Crop.h"

struct CropDefinition{
    CropType crop_type;
    std::string name;
    int days_to_sprout;
    int days_to_growing;
    int days_to_mature;
    int harvest_quantity;
};


const CropDefinition& GetCropDefinition(CropType crop_type);
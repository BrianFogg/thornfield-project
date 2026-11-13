#include <stdexcept>

#include "CropDefinition.h"

const CropDefinition& GetCropDefinition(CropType crop_type){
    switch(crop_type){
        case(CropType::Wheat): {
            static const CropDefinition wheat_definition = {
                CropType::Wheat, // Crop Type
                "Wheat", // Name
                2, // Days to sprout
                5, // Days to growing
                8, // Days to mature
                3 // Harvest quantity
            };
            return wheat_definition;
        }
        case(CropType::Carrot): {
            static const CropDefinition carrot_definition = {
                CropType::Carrot, // Crop Type
                "Carrot", // Name
                1, // Days to sprout
                3, // Days to growing
                5, // Days to mature
                2 // Harvest quantity
            };
            return carrot_definition;
        }
        case(CropType::Potato): {
            static const CropDefinition potato_definition = {
                    CropType::Potato, // Crop Type
                    "Potato", // Name
                    2, // Days to sprout
                    4, // Days to growing
                    7, // Days to mature
                    4 // Harvest quantity
                };
                return potato_definition;
        }
        case(CropType::Corn): {
            static const CropDefinition corn_definition = {
                    CropType::Corn, // Crop Type
                    "Corn", // Name
                    3, // Days to sprout
                    7, // Days to growing
                    12, // Days to mature
                    5 // Harvest quantity
                };
                return corn_definition;
        }
        default:
            throw std::invalid_argument("Unexpected CropType value");
    }
}
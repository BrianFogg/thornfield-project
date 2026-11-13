#include "Crop.h"
#include "CropDefinition.h"

Crop::Crop(CropType type)
    : type(type){
}

GrowthStage Crop::GetGrowthStage() const{
    const CropDefinition& definition = GetCropDefinition(type);
    if (age_days < definition.days_to_sprout){return GrowthStage::Seed;}
    else if ((age_days < definition.days_to_growing)){return GrowthStage::Sprout;}
    else if ((age_days < definition.days_to_mature)){return GrowthStage::Growing;}
    return GrowthStage::Mature;
}
    
bool Crop::IsMature() const{
    return GetGrowthStage() == GrowthStage::Mature;
}
    
void Crop::AdvanceDay(){
    age_days+=1;
}

const char* CropTypeToString(CropType type){
    switch(type){
        case(CropType::Wheat):
            return "Wheat";
        case(CropType::Potato):
            return "Potato";
        case(CropType::Carrot):
            return "Carrot";
        case(CropType::Corn):
            return "Corn";
    }
    return "Unknown";
}

const char* GrowthStageToString(GrowthStage growth){
    switch(growth){
        case(GrowthStage::Seed):
            return "Seed";
        case(GrowthStage::Sprout):
            return "Sprout";
        case(GrowthStage::Growing):
            return "Growing";
        case(GrowthStage::Mature):
            return "Mature";
    }
    return "Unknown";
}
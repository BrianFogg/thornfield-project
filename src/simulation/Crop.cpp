#include "Crop.h"

Crop::Crop(CropType type)
    : type(type){
}

GrowthStage Crop::GetGrowthStage() const{
    if (age_days < 1){return GrowthStage::Seed;}
    else if ((age_days < 2)){return GrowthStage::Sprout;}
    else if ((age_days <= 3)){return GrowthStage::Growing;}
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
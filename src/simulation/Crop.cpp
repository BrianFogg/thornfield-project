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
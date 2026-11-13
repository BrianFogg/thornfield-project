#pragma once

enum class CropType{
    Wheat,
    Carrot,
    Potato,
    Corn
};

enum class GrowthStage{
    Seed,
    Sprout,
    Growing,
    Mature
};

class Crop {
    private:
        CropType type;
        int age_days = 0;

    public:
        Crop(CropType type);

        CropType GetType() const {return type;}
        int GetAgeDays() const {return age_days;}


        GrowthStage GetGrowthStage() const;
        bool IsMature() const;
        void AdvanceDay();
};

const char* CropTypeToString(CropType type);
const char* GrowthStageToString(GrowthStage growth);
#include "Season.h"

const char* SeasonToString(Season season){
    switch(season){
        case(Season::Spring):
            return "Spring";
        case(Season::Summer):
            return "Summer";
        case(Season::Autumn):
            return "Autumn";
        case(Season::Winter):
            return "Winter";
    }
    return "Unknown";
}
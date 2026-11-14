#include "app/GameApp.h"
#include <algorithm>

void GameApp::RenderTopBar(){

    const int header_padding = 20;
    const int header_spacing = 25;
    const int header_content_y = 16;
    const int icon_size = 32;

    const int title_width = 145;
    const int day_width = 115;

    std::string title = "THORNFIELD";
    std::string day_text = "Day: " + std::to_string(game_time.GetDay());
    std::string season_text = std::string(SeasonToString(game_time.GetSeason()));

    SDL_Texture* current_season_icon = nullptr;
    switch (game_time.GetSeason()){
        case Season::Spring:
            current_season_icon = spring_icon;
            break;

        case Season::Summer:
            current_season_icon = summer_icon;
            break;

        case Season::Autumn:
            current_season_icon = autumn_icon;
            break;

        case Season::Winter:
            current_season_icon = winter_icon;
            break;
    }

    int title_x = header_padding;
    int title_end_x = title_x + title_width;

    int day_x = title_end_x + header_spacing;
    int day_end_x = day_x + day_width;

    int season_x = day_end_x + header_spacing;
    int season_text_x = season_x + icon_size + 13;

    //Header
    DrawPanel(0,0,window_width,top_bar_height);
    DrawText(title,title_x,header_content_y,font);
    SDL_SetRenderDrawColor(renderer,95,76,55,255);

    if (window_width > title_end_x){
        SDL_RenderLine(renderer,title_end_x,12,title_end_x,top_bar_height - 12);
    }

    if (window_width > day_end_x + header_spacing){
        DrawText(day_text,day_x,header_content_y,font);

        SDL_RenderLine(renderer,day_end_x,12,day_end_x,top_bar_height - 12);
    }

    if (window_width > season_text_x + 100){
        SDL_FRect header_season_icon_rect = {
            static_cast<float>(season_x),
            static_cast<float>(header_content_y),
            static_cast<float>(icon_size),
            static_cast<float>(icon_size)
        };

        if (current_season_icon){
            SDL_RenderTexture(renderer,current_season_icon,nullptr,&header_season_icon_rect);
        }

        DrawText(season_text,season_text_x,header_content_y,font);
    }

    SDL_SetRenderDrawColor(renderer,115,90,60,255);
    SDL_RenderLine(
        renderer,
        0,
        static_cast<float>(top_bar_height - 1),
        static_cast<float>(window_width),
        static_cast<float>(top_bar_height - 1)
    );
}


void GameApp::RenderSidebar(){

    const int panel_gap = 10;
    const int icon_size = 32;
    const int icon_offset_x = 12;
    const int icon_offset_y = 8;

    const int inventory_row_height = 30;
    const int inventory_count = static_cast<int>(peasant.GetInventory().size());
    const int visible_rows = std::max(1, inventory_count);

    const int inventory_height = 45 + visible_rows * inventory_row_height;
    const int tile_height = 155;
    const int agent_height = 100;
    const int farming_height = 125;

    std::string inventory_text = "INVENTORY";

    std::string tile_text = "CURRENT TILE";
    std::string position_text = "Position: " + std::to_string(peasant.GetGridX()) + " , " + std::to_string(peasant.GetGridY());
    const Tile& current_tile = farm.GetTile(peasant.GetGridX(),peasant.GetGridY());

    std::string terrain_text = std::string("Terrain: ") + TileTypeToString(current_tile.type);

    std::string crop_text = "Crop: None";
    std::string growth_text = "Growth: None";

    if (current_tile.crop.has_value()){
        crop_text = std::string("Crop: ") + CropTypeToString(current_tile.crop->GetType());
        growth_text = std::string("Growth: ") + GrowthStageToString(current_tile.crop->GetGrowthStage());
    }

    std::string farming_text = "FARMING";
    std::string till_text = "T Till";
    std::string plant_text = "P Plant";
    std::string harvest_text = "H Harvest";

    std::string agent_title_text = "AGENT STATUS";
    std::string agent_count_text = "Agent: 1";
    std::string agent_path_text = "Path: Idle";

    if (path_step_index > 0){
        agent_path_text = "Path: Active";
    }

    std::string event_text = "EVENT LOG";

    int text_x = sidebar_x + panel_padding;
    int current_y = sidebar_y;

    int inventory_y = current_y;
    current_y += inventory_height + panel_gap;

    int tile_y = current_y;
    current_y += tile_height + panel_gap;

    int agent_y = current_y;
    current_y += agent_height + panel_gap;

    int farming_y = current_y;
    current_y += farming_height + panel_gap;

    int event_panel_y = current_y;
    int event_panel_height = window_height - event_panel_y - sidebar_margin;

    if (event_panel_height < 0){event_panel_height = 0;}

    //Sidebar clipping
    int available_height = window_height - sidebar_y - sidebar_margin;

    if (available_height <= 0){return;}

    SDL_Rect sidebar_clip = {
        sidebar_x,
        sidebar_y,
        sidebar_width,
        available_height
    };

    SDL_SetRenderClipRect(renderer,&sidebar_clip);

    //Inventory
    DrawPanel(sidebar_x, inventory_y, sidebar_width, inventory_height);

    SDL_FRect wheat_icon_rect = {
        static_cast<float>(sidebar_x + icon_offset_x),
        static_cast<float>(inventory_y + icon_offset_y),
        static_cast<float>(icon_size),
        static_cast<float>(icon_size)
    };

    SDL_RenderTexture(renderer, wheat_icon, nullptr, &wheat_icon_rect);
    DrawText(inventory_text, text_x + 40, inventory_y + 10, font);

    int inventory_text_y = inventory_y + 40;

    if (peasant.GetInventory().empty()) {
        DrawText("Empty", text_x, inventory_text_y, font);
    } else {
        for (const auto& [crop_type, quantity] : peasant.GetInventory()) {
            std::string inventory_entry_text = std::string(CropTypeToString(crop_type)) + ": " + std::to_string(quantity);

            DrawText(inventory_entry_text, text_x, inventory_text_y, font);
            inventory_text_y += inventory_row_height;
        }
    }

    //Current Tile
    DrawPanel(sidebar_x,tile_y,sidebar_width,tile_height);

    SDL_FRect tile_icon_rect = {
        static_cast<float>(sidebar_x + icon_offset_x),
        static_cast<float>(tile_y + icon_offset_y),
        static_cast<float>(icon_size),
        static_cast<float>(icon_size)
    };

    SDL_RenderTexture(renderer,tile_icon,nullptr,&tile_icon_rect);
    DrawText(tile_text,text_x + 40,tile_y + 10,font);
    DrawText(position_text,text_x,tile_y + 40,font);
    DrawText(terrain_text,text_x,tile_y + 70,font);
    DrawText(crop_text,text_x,tile_y + 100,font);
    DrawText(growth_text,text_x,tile_y + 130,font);

    //Agent Status
    DrawPanel(sidebar_x,agent_y,sidebar_width,agent_height);

    SDL_FRect agent_icon_rect = {
        static_cast<float>(sidebar_x + icon_offset_x),
        static_cast<float>(agent_y + icon_offset_y),
        static_cast<float>(icon_size),
        static_cast<float>(icon_size)
    };

    SDL_RenderTexture(renderer,agent_icon,nullptr,&agent_icon_rect);
    DrawText(agent_title_text,text_x + 40,agent_y + 10,font);
    DrawText(agent_count_text,text_x,agent_y + 40,font);
    DrawText(agent_path_text,text_x,agent_y + 70,font);

    //Farming
    DrawPanel(sidebar_x,farming_y,sidebar_width,farming_height);

    SDL_FRect hoe_icon_rect = {
        static_cast<float>(sidebar_x + icon_offset_x),
        static_cast<float>(farming_y + icon_offset_y),
        static_cast<float>(icon_size),
        static_cast<float>(icon_size)
    };

    SDL_RenderTexture(renderer,hoe_icon,nullptr,&hoe_icon_rect);
    DrawText(farming_text,text_x + 40,farming_y + 10,font);
    DrawText(till_text,text_x,farming_y + 40,font);
    DrawText(plant_text,text_x,farming_y + 70,font);
    DrawText(harvest_text,text_x,farming_y + 100,font);

    //Event Log
    if (event_panel_height > 0){
        DrawPanel(sidebar_x,event_panel_y,sidebar_width,event_panel_height);

        SDL_FRect event_icon_rect = {
            static_cast<float>(sidebar_x + icon_offset_x),
            static_cast<float>(event_panel_y + 10),
            static_cast<float>(icon_size),
            static_cast<float>(icon_size)
        };

        SDL_RenderTexture(renderer,event_icon,nullptr,&event_icon_rect);
        DrawText(event_text,text_x + 40,event_panel_y + 10,font);

        int event_y = event_panel_y + 45;

        SDL_Rect event_clip = {
            sidebar_x + panel_padding,
            event_y,
            sidebar_width - panel_padding * 2,
            event_panel_height - 50
        };

        if (event_clip.w > 0 && event_clip.h > 0){
            SDL_SetRenderClipRect(renderer,&event_clip);

            for (auto it = event_log.rbegin();it != event_log.rend();++it){
                if (event_y + 25 > event_panel_y + event_panel_height - 5){break;}

                DrawText(it->message,text_x,event_y,font);
                event_y += 25;
            }
        }
    }

    //Reset clipping
    SDL_SetRenderClipRect(renderer,nullptr);
}




void GameApp::RenderCropSelection(){
    const float popup_width = 460.0f;
    const float popup_height = 310.0f;
    const float popup_x = (window_width - popup_width) / 2.0f;
    const float popup_y = (window_height - popup_height) / 2.0f;

    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);

    SDL_FRect overlay_rect = {
        0.0f,
        0.0f,
        static_cast<float>(window_width),
        static_cast<float>(window_height)
    };

    SDL_SetRenderDrawColor(renderer,0,0,0,140);
    SDL_RenderFillRect(renderer,&overlay_rect);

    DrawPanel(popup_x,popup_y,popup_width,popup_height);

    DrawText("SELECT CROP",popup_x + 145.0f,popup_y + 18.0f,font);
    SDL_SetRenderDrawColor(renderer,95,76,55,255);
    SDL_RenderLine(renderer,popup_x + 20.0f,popup_y + 58.0f,
                   popup_x + popup_width - 20.0f,popup_y + 58.0f);

    //Crop options
    struct CropOption {
        CropType type;
        const char* name;
        SDL_Texture* icon;
    };

    const CropOption crop_options[4] = {
        {CropType::Wheat, "1  Wheat", wheat_icon},
        {CropType::Carrot, "2  Carrot", carrot_icon},
        {CropType::Potato, "3  Potato", potato_icon},
        {CropType::Corn, "4  Corn", corn_icon}
    };

    const float option_width = 200.0f;
    const float option_height = 80.0f;
    const float option_gap = 16.0f;

    const float start_x = popup_x + 22.0f;
    const float start_y = popup_y + 72.0f;

    for (int i = 0;i < 4;i++){
        int column = i % 2;
        int row = i / 2;
        float option_x = start_x + column * (option_width + option_gap);
        float option_y = start_y + row * (option_height + option_gap);

        DrawPanel(option_x,option_y,option_width,option_height);

        SDL_FRect icon_rect = {
            option_x + 14.0f,
            option_y + 20.0f,
            40.0f,
            40.0f
        };

        if (crop_options[i].icon){SDL_RenderTexture(renderer,crop_options[i].icon,nullptr,&icon_rect);}

        DrawText(crop_options[i].name,
                 option_x + 65.0f,
                 option_y + 25.0f,
                 font);
    }

    SDL_SetRenderDrawColor(renderer,95,76,55,255);
    SDL_RenderLine(renderer,popup_x + 20.0f,popup_y + 263.0f, popup_x + popup_width - 20.0f,popup_y + 263.0f);

    DrawText("1-4: Plant     ESC: Cancel",
             popup_x + 100.0f,
             popup_y + 279.0f,
             debug_font);
}
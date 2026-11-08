#include "app/GameApp.h"


void GameApp::RenderTopBar(){
    std::string title = "THORNFIELD";
    std::string day_text = "Day: " + std::to_string(game_time.GetDay());
    std::string season_text = std::string(SeasonToString(game_time.GetSeason()));

    SDL_Texture* current_season_icon = nullptr;
    switch (game_time.GetSeason()) {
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

    //Header
    DrawPanel(0, 0, window_width, top_bar_height);

    DrawText(title, 20, 16, font);

    SDL_SetRenderDrawColor(renderer, 95, 76, 55, 255);
    SDL_RenderLine(renderer, 165, 12, 165, top_bar_height - 12);

    DrawText(day_text, 190, 16, font);

    SDL_RenderLine(renderer, 305, 12, 305, top_bar_height - 12);

    SDL_FRect header_season_icon_rect = {
        330.0f,
        16.0f,
        32.0f,
        32.0f
    };

    SDL_RenderTexture(
        renderer,
        current_season_icon,
        nullptr,
        &header_season_icon_rect
    );

    DrawText(season_text, 375, 16, font);

    SDL_SetRenderDrawColor(renderer, 115, 90, 60, 255);
    SDL_RenderLine(
        renderer,
        0,
        static_cast<float>(top_bar_height - 1),
        static_cast<float>(window_width),
        static_cast<float>(top_bar_height - 1)
    );
}


void GameApp::RenderSidebar(){
    std::string inventory_text = "INVENTORY";
    std::string wheat_text = "Wheat: " + std::to_string(peasant.GetWheatCount());

    std::string tile_text = "CURRENT TILE";
    std::string position_text = "Position: " + std::to_string(peasant.GetGridX()) + " , " + std::to_string(peasant.GetGridY());
    const Tile& current_tile = farm.GetTile(peasant.GetGridX(), peasant.GetGridY());

    std::string terrain_text = std::string("Terrain: ") + TileTypeToString(current_tile.type);

    std::string crop_text = "Crop: None";
    std::string growth_text = "Growth: None";

    if (current_tile.crop.has_value()) {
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
    if (path_step_index > 0) {
        agent_path_text = "Path: Active";
    }

    std::string event_text = "EVENT LOG";

    int text_x = sidebar_x + panel_padding;

    SDL_FRect wheat_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 8),
        32.0f,
        32.0f
    };

    SDL_FRect tile_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 93),
        32.0f,
        32.0f
    };

    SDL_FRect hoe_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 368),
        32.0f,
        32.0f
    };

    SDL_FRect agent_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(sidebar_y + 260),
        32.0f,
        32.0f
    };


    //Inventory
    DrawPanel(sidebar_x, sidebar_y, sidebar_width, 75);
    SDL_RenderTexture(renderer, wheat_icon, nullptr, &wheat_icon_rect);
    DrawText(inventory_text, text_x + 40, sidebar_y + 10, font);
    DrawText(wheat_text, text_x, sidebar_y + 40, font);

    //Current Tile
    DrawPanel(sidebar_x, sidebar_y + 85, sidebar_width, 155);
    SDL_RenderTexture(renderer, tile_icon, nullptr, &tile_icon_rect);
    DrawText(tile_text, text_x + 40, sidebar_y + 95, font);
    DrawText(position_text, text_x, sidebar_y + 125, font);
    DrawText(terrain_text, text_x, sidebar_y + 155, font);
    DrawText(crop_text, text_x, sidebar_y + 185, font);
    DrawText(growth_text, text_x, sidebar_y + 215, font);

    //Agent Status
    DrawPanel(sidebar_x, sidebar_y + 250, sidebar_width, 100);
    SDL_RenderTexture(renderer, agent_icon, nullptr, &agent_icon_rect);
    DrawText(agent_title_text, text_x + 40, sidebar_y + 260, font);
    DrawText(agent_count_text, text_x, sidebar_y + 290, font);
    DrawText(agent_path_text, text_x, sidebar_y + 320, font);

    //Farming
    DrawPanel(sidebar_x, sidebar_y + 360, sidebar_width, 125);
    SDL_RenderTexture(renderer, hoe_icon, nullptr, &hoe_icon_rect);
    DrawText(farming_text, text_x + 40, sidebar_y + 370, font);
    DrawText(till_text, text_x, sidebar_y + 400, font);
    DrawText(plant_text, text_x, sidebar_y + 430, font);
    DrawText(harvest_text, text_x, sidebar_y + 460, font);

    //Event Log
    int event_panel_y = sidebar_y + 495;
    int event_panel_height = window_height - event_panel_y - sidebar_margin;

    SDL_FRect event_icon_rect = {
        static_cast<float>(sidebar_x + 12),
        static_cast<float>(event_panel_y + 10),
        32.0f,
        32.0f
    };

    DrawPanel(sidebar_x, event_panel_y, sidebar_width, event_panel_height);
    SDL_RenderTexture(renderer, event_icon, nullptr, &event_icon_rect);
    DrawText(event_text, text_x + 40, event_panel_y + 10, font);

    int event_y = event_panel_y + 45;

    for (const auto& event : event_log){
        if (event_y + 25 > window_height - sidebar_margin){break;}

        DrawText(event, text_x, event_y, font);
        event_y += 25;
    }
}
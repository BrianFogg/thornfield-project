#include <SDL3/SDL.h>
#include "GameApp.h"

GameApp::GameApp(int window_width,int window_height){
    GameApp::window_width = window_width;
    GameApp::window_height = window_height;
}

GameApp::~GameApp(){
    if (renderer) {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window) {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();
}

bool GameApp::Initialize(){
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Couldn't create sub systems: %s", SDL_GetError());
        return false;
    }

    GameApp::window = SDL_CreateWindow("Brine & Beyond", GameApp::window_width, GameApp::window_height, 0);
    if (!GameApp::window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        return false;
    }

    GameApp::renderer = SDL_CreateRenderer(window,nullptr);
    if (!GameApp::renderer) {
        SDL_Log("Couldn't create renderer: %s", SDL_GetError());
        return false;
    }

    return true;
}

void GameApp::Running(){
    SDL_Event event;
    while (running){
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                GameApp::Quit();
            }
        }
    GameApp::Render();
    }
}

void GameApp::Render(){
    SDL_SetRenderDrawColor(renderer,15,15,15,255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_FRect rectangle{player_x, player_y, player_width, player_height};
    SDL_RenderFillRect(renderer,&rectangle);

    SDL_RenderPresent(renderer);
}

void GameApp::Update(){

}

void GameApp::Quit(){
    running = false;
}
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "GameApp.h"

GameApp::GameApp(int window_width,int window_height){
    GameApp::window_width = window_width;
    GameApp::window_height = window_height;
}

GameApp::~GameApp(){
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
    }
}

void GameApp::Quit(){
    running = false;
}
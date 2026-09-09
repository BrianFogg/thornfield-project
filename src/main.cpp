#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{

    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("Couldn't create sub systems: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Brine & Beyond", 800, 600, 0);
    if (!window) {
        SDL_Log("Couldn't create window: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }
    }


    SDL_DestroyWindow(window);
    SDL_Quit();
}
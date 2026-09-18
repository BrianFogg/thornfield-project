#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "app/GameApp.h"

int main(int argc, char* argv[])
{
    GameApp game(800, 600);

    if (!game.Initialize()){
        return 1;
    }
    
    game.Running();

    return 0;
}
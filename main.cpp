#include "Game.h"
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]){
    Game game(900, 600);
    if(!game.init()) return 1;
    game.run();
    return 0;
}
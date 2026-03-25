#ifndef GAME_H
#define GAME_H

#include "Screens.h"
#include "PlayScreen.h"

class Game {
    SDL_Window*   win = nullptr;
    SDL_Renderer* ren = nullptr;
    int W, H;
    bool running  = true;
    GameState state = GameState::MENU;

    MenuScreen*  menu  = nullptr;
    GuideScreen* guide = nullptr;
    PlayScreen*  play  = nullptr;

    Uint64 lastTick = 0;

public:
    Game(int w=900, int h=600);
    ~Game();

    bool init();
    void handleEvents();
    void update();
    void draw();
    void handleKeys();
    void run();
};

#endif

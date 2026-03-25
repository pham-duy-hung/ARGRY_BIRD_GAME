#ifndef SCREENS_H
#define SCREENS_H

#include "Entity.h"
#include <vector>

enum class GameState { MENU, GUIDE, PLAYING, GAMEOVER };

class MenuScreen {
    SDL_Renderer* ren;
    int W, H;
    float time = 0;
    int highScore = 0;

    Button btnPlay, btnGuide, btnQuit;
    std::vector<Cloud>    clouds;
    std::vector<Bird> birds;
    std::vector<PigDeco>  pigs;   // heo bay theo sau chim
    float titleBounce = 0;

    void drawBackground();
    void drawTitle();
    void drawHighScore();
    void drawVersion();

public:
    GameState nextState = GameState::MENU;
    bool shouldQuit = false;

    MenuScreen(SDL_Renderer* r, int w, int h);
    void repositionButtons();
    void resize(int w, int h);
    void handleEvent(const SDL_Event& e);
    void update(float dt);
    void draw();
    void setHighScore(int s);
};

class GuideScreen {
    SDL_Renderer* ren;
    int W, H;
    Button btnBack;

public:
    bool goBack = false;

    GuideScreen(SDL_Renderer* r, int w, int h);
    void reposition();
    void resize(int w, int h);
    void handleEvent(const SDL_Event& e);
    void draw();
};

#endif
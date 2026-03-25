#include "Game.h"
#include <string>

Game::Game(int w, int h): W(w), H(h){}

Game::~Game(){
    delete menu;
    delete guide;
    delete play;
    if(ren) SDL_DestroyRenderer(ren);
    if(win) SDL_DestroyWindow(win);
    SDL_Quit();
}

bool Game::init(){
    SDL_Init(SDL_INIT_VIDEO);
    win = SDL_CreateWindow("Angry Birds", W, H, SDL_WINDOW_RESIZABLE);
    if(!win) return false;
    ren = SDL_CreateRenderer(win, nullptr);
    if(!ren) return false;
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

    menu  = new MenuScreen(ren, W, H);
    guide = new GuideScreen(ren, W, H);
    play  = new PlayScreen(ren, W, H);
    lastTick = SDL_GetTicks();
    return true;
}

void Game::handleEvents(){
    SDL_Event e;
    while(SDL_PollEvent(&e)){
        if(e.type == SDL_EVENT_QUIT) running = false;

        if(e.type == SDL_EVENT_WINDOW_RESIZED){
            W = e.window.data1;
            H = e.window.data2;
            menu->resize(W, H);
            guide->resize(W, H);
            play->resize(W, H);
        }

        if(state == GameState::MENU)    menu->handleEvent(e);
        if(state == GameState::GUIDE)   guide->handleEvent(e);
        if(state == GameState::PLAYING) play->handleEvent(e);
    }
}

void Game::update(){
    Uint64 now = SDL_GetTicks();
    float dt = (now - lastTick) / 1000.0f;
    lastTick = now;

    if(state == GameState::MENU){
        menu->update(dt);
        if(menu->shouldQuit) running = false;
        if(menu->nextState != GameState::MENU){
            state = menu->nextState;
            menu->nextState = GameState::MENU;
            // Reset màn chơi mỗi lần vào
            if(state == GameState::PLAYING) play->reset();
        }
    }

    if(state == GameState::GUIDE){
        if(guide->goBack){
            state = GameState::MENU;
            guide->goBack = false;
        }
    }

    if(state == GameState::PLAYING){
        play->update(dt);
        if(play->goMenu){
            state = GameState::MENU;
            play->goMenu = false;
        }
    }
}

void Game::draw(){
    SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    SDL_RenderClear(ren);

    if(state == GameState::MENU)    menu->draw();
    if(state == GameState::GUIDE)   guide->draw();
    if(state == GameState::PLAYING) play->draw();

    SDL_RenderPresent(ren);
}

void Game::handleKeys(){
    const bool* keys = SDL_GetKeyboardState(nullptr);
    if(keys[SDL_SCANCODE_ESCAPE] && state == GameState::PLAYING){
        state = GameState::MENU;
        play->reset();
    }
}

void Game::run(){
    while(running){
        handleEvents();
        handleKeys();
        update();
        draw();
    }
}

#ifndef COMMON_H
#define COMMON_H

#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include <cmath>

struct Color {
    Uint8 r, g, b, a;
    Color(Uint8 r=255, Uint8 g=255, Uint8 b=255, Uint8 a=255);
};

void setColor(SDL_Renderer* ren, Color c);
void fillRect(SDL_Renderer* ren, float x, float y, float w, float h, Color c);
void drawRect(SDL_Renderer* ren, float x, float y, float w, float h, Color c, float thick=2);
void fillCircle(SDL_Renderer* ren, float cx, float cy, float rad, Color c);
void drawChar(SDL_Renderer* ren, char ch, float x, float y, float scale, Color c);
void drawText(SDL_Renderer* ren, const std::string& s, float x, float y, float scale, Color c);
float textWidth(const std::string& s, float scale);
void drawCircle(SDL_Renderer* ren, float cx, float cy, float rad, Color c, int thick = 2);
#endif
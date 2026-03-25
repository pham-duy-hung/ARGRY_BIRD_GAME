#ifndef ENTITY_H
#define ENTITY_H

#include "Common.h"

// --- Lớp Button ---
class Button {
public:
    float x, y, w, h;
    std::string label;
    Color bgColor, hoverColor, textColor, borderColor;
    bool hovered = false;
    bool visible = true;

    Button(float x, float y, float w, float h, const std::string& lbl,
           Color bg, Color hov, Color txt, Color brd);

    void reposition(float nx, float ny, float nw, float nh);
    bool contains(float mx, float my);
    void update(float mx, float my);
    void draw(SDL_Renderer* ren);
    bool clicked(float mx, float my);
};

// --- Struct Cloud ---
struct Cloud {
    float x, y, speed, size;
    Cloud(float x, float y, float spd, float sz);
    void update(float dt, float W);
    void draw(SDL_Renderer* ren);
};

// --- Struct Bird ---
struct Bird {
    float x, y, speed;
    Bird(float x, float y, float spd);
    void update(float dt, float W);
    void draw(SDL_Renderer* ren, float t);
};

// --- Struct PigDeco (heo trang trí bay theo sau chim) ---
struct PigDeco {
    float x, y, speed;
    float offset;   // độ trễ so với bird phía trước
    PigDeco(float x, float y, float spd, float offset = 60.0f);
    void update(float dt, float W);
    void draw(SDL_Renderer* ren, float t);
};

// --- Lớp Pig ---
enum class PigType { NORMAL, KING };

class Pig {
public:
    float x, y, radius;
    float hp     = 50.0f;
    bool  isAlive = true;
    PigType type;

    Pig(float x, float y, PigType t = PigType::NORMAL);
    void takeDamage(float dmg);
    void draw(SDL_Renderer* ren, float time);
};

#endif
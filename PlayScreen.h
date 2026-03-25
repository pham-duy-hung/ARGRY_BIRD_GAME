#ifndef PLAYSCREEN_H
#define PLAYSCREEN_H

#include "Entity.h"
#include "Screens.h"
#include <vector>

/* ============================================================
 *  Bird (chim thật trong gameplay)
 * ============================================================ */
enum class BirdState { WAITING, FLYING, DEAD };

struct Bird {
    float x, y;
    float vx, vy;
    float radius = 16.0f;
    BirdState state = BirdState::WAITING;

    // Lưu quỹ đạo để vẽ đường chấm chấm
    std::vector<std::pair<float,float>> trail;

    Bird(float x, float y) : x(x), y(y) {}

    void launch(float velX, float velY) {
        vx = velX;
        vy = velY;
        state = BirdState::FLYING;
    }

    void update(float dt, float gravity) {
        if (state != BirdState::FLYING) return;
        vy += gravity * dt;
        x  += vx * dt;
        y  += vy * dt;
        // Lưu trail mỗi vài frame
        if (trail.size() < 200)
            trail.push_back({x, y});
    }

    void draw(SDL_Renderer* ren, float time);
};

/* ============================================================
 *  Block (khối gỗ cản đường)
 * ============================================================ */
struct Block {
    float x, y, w, h;
    float hp = 80.0f;
    bool  isAlive = true;

    Block(float x, float y, float w=40, float h=40)
        : x(x), y(y), w(w), h(h) {}

    void takeDamage(float dmg) {
        hp -= dmg;
        if (hp <= 0) isAlive = false;
    }

    void draw(SDL_Renderer* ren);
};

/* ============================================================
 *  Sling (dây ná)
 * ============================================================ */
struct Sling {
    float x, y;        // vị trí đầu chạc ná
    float forkH;       // chiều cao chạc

    Sling(float x, float y, float forkH = 80.0f)
        : x(x), y(y), forkH(forkH) {}

    void draw(SDL_Renderer* ren, float birdX, float birdY, bool isDragging);
};

/* ============================================================
 *  PlayScreen
 * ============================================================ */
class PlayScreen {
    SDL_Renderer* ren;
    int W, H;

    // Vật lý
    float gravity    = 600.0f;   // px/s²
    float groundY;               // y mặt đất

    // Dây ná
    Sling sling;
    float slingX, slingY;        // gốc ná (tính theo tỉ lệ màn)

    // Chim
    std::vector<Bird> birds;     // hàng chờ
    int  activeBird  = 0;        // chỉ số chim đang/sắp bắn
    bool isDragging  = false;
    float dragX, dragY;
    float maxPull    = 80.0f;    // kéo tối đa (px)
    float launchPow  = 5.5f;     // hệ số lực

    // Heo & khối
    std::vector<Pig>   pigs;
    std::vector<Block> blocks;

    // Trạng thái
    bool birdLanded  = false;    // chim vừa chạm đất/heo
    float landTimer  = 0;        // đợi 1.5s rồi chuyển chim tiếp

    // Camera scroll
    float camX = 0;

    // Kết quả
    int  stars       = 0;
    bool levelDone   = false;

    // Vẽ nền
    void drawBackground();
    void drawGround();
    void drawHUD();
    void drawStarResult();

    // Logic
    void checkCollisions();
    void nextBird();
    void calcStars();

    // Helper kéo thả
    std::pair<float,float> clampedPull(float mx, float my);

public:
    GameState nextState = GameState::PLAYING;
    bool goMenu = false;

    PlayScreen(SDL_Renderer* r, int w, int h);

    void resize(int w, int h);
    void handleEvent(const SDL_Event& e);
    void update(float dt);
    void draw();

    void reset();   // reset về đầu màn
};

#endif

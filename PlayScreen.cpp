#include "PlayScreen.h"
#include "Common.h"
#include <cmath>
#include <string>
#include <algorithm>

/* ============================================================
 *  Bird::draw
 * ============================================================ */
void Bird::draw(SDL_Renderer* ren, float time) {
    if (state == BirdState::DEAD) return;

    // Vẽ trail (đường chấm chấm quỹ đạo)
    for (int i = 0; i < (int)trail.size(); i += 6) {
        float alpha = (float)i / trail.size();
        fillCircle(ren, trail[i].first, trail[i].second,
                   2.5f, Color(255,255,100, (Uint8)(180*alpha)));
    }

    float cx = x, cy = y;
    float bob = (state == BirdState::FLYING) ? 0 : sinf(time*3)*3;
    cy += bob;

    // Thân
    fillCircle(ren, cx,   cy,   radius,        Color(220, 50,  50));
    fillCircle(ren, cx-1, cy-1, radius*0.80f,  Color(240, 80,  80));

    // Bụng
    fillCircle(ren, cx+4, cy+5, radius*0.55f,  Color(240,200,150));

    // Mắt
    fillCircle(ren, cx+6, cy-5, radius*0.28f,  Color(255,255,255));
    fillCircle(ren, cx+8, cy-5, radius*0.14f,  Color(20, 20,  20));
    // Ánh sáng mắt
    fillCircle(ren, cx+9, cy-6, radius*0.06f,  Color(255,255,255,200));

    // Lông mày tức giận
    setColor(ren, Color(80,40,20));
    SDL_RenderLine(ren, cx+3,cy-11, cx+13,cy-8);
    SDL_RenderLine(ren, cx+3,cy-10, cx+13,cy-7);

    // Mỏ
    fillCircle(ren, cx+13, cy-1, radius*0.25f, Color(255,180,0));

    // Lông đỉnh
    fillCircle(ren, cx-1, cy-radius-2, radius*0.30f, Color(190,30,30));
    fillCircle(ren, cx+4, cy-radius-5, radius*0.22f, Color(210,40,40));

    // Đuôi
    fillCircle(ren, cx-radius+2, cy+4, radius*0.35f, Color(180,30,30));
}

/* ============================================================
 *  Block::draw
 * ============================================================ */
void Block::draw(SDL_Renderer* ren) {
    if (!isAlive) return;

    // Màu thay đổi theo hp
    Uint8 damage = (Uint8)(255 * (1.0f - hp/80.0f));
    Color wood(160-damage, 100-damage/2, 40, 255);
    Color woodLight(190-damage, 130-damage/2, 60, 255);

    // Thân khối
    fillRect(ren, x+3, y+3, w, h, Color(0,0,0,60));   // bóng
    fillRect(ren, x,   y,   w, h, wood);
    fillRect(ren, x+3, y+3, w-6, h*0.4f, woodLight);  // highlight

    // Viền
    drawRect(ren, x, y, w, h, Color(100,60,20), 2);

    // Vân gỗ
    setColor(ren, Color(120,70,25,80));
    SDL_RenderLine(ren, x+5, y+h*0.3f, x+w-5, y+h*0.3f);
    SDL_RenderLine(ren, x+5, y+h*0.6f, x+w-5, y+h*0.6f);
}

/* ============================================================
 *  Sling::draw
 * ============================================================ */
void Sling::draw(SDL_Renderer* ren, float birdX, float birdY, bool isDragging) {
    // Cọc gỗ ná
    float poleW = 12.0f;
    fillRect(ren, x - poleW/2, y - forkH, poleW, forkH + 20, Color(110,70,30));
    drawRect(ren, x - poleW/2, y - forkH, poleW, forkH + 20, Color(80,50,20), 2);

    // Chạc chữ Y
    float forkL = x - 18, forkR = x + 18;
    float forkTop = y - forkH;

    setColor(ren, Color(90,55,20));
    // Nhánh trái
    for(int i=-2;i<=2;i++)
        SDL_RenderLine(ren, x+i, y-forkH+25, forkL+i, forkTop);
    // Nhánh phải
    for(int i=-2;i<=2;i++)
        SDL_RenderLine(ren, x+i, y-forkH+25, forkR+i, forkTop);

    if (!isDragging) return;

    // Dây thun khi kéo
    setColor(ren, Color(60,40,20));
    // Dây trái: từ chạc trái → chim
    for(int i=-1;i<=1;i++){
        SDL_RenderLine(ren, forkL, forkTop+i, birdX+i, birdY);
        SDL_RenderLine(ren, forkR, forkTop+i, birdX+i, birdY);
    }
}

/* ============================================================
 *  PlayScreen constructor - tạo màn chơi mẫu
 * ============================================================ */
PlayScreen::PlayScreen(SDL_Renderer* r, int w, int h)
    : ren(r), W(w), H(h),
      sling(0, 0)   // sẽ tính lại trong reset()
{
    reset();
}

void PlayScreen::resize(int w, int h) { W=w; H=h; reset(); }

void PlayScreen::reset() {
    groundY  = H * 0.82f;
    slingX   = W * 0.18f;
    slingY   = groundY;
    sling    = Sling(slingX, slingY, 90.0f);
    camX     = 0;
    activeBird = 0;
    birdLanded = false;
    landTimer  = 0;
    levelDone  = false;
    stars      = 0;
    goMenu     = false;
    nextState  = GameState::PLAYING;

    // --- Tạo hàng chim chờ ---
    birds.clear();
    float bqx = slingX - 60;   // hàng chờ bên trái ná
    for (int i = 0; i < 4; i++) {
        birds.emplace_back(bqx - i*38.0f, groundY - 16.0f);
    }
    // Chim đầu tiên lên ná
    birds[0].x = slingX;
    birds[0].y = slingY - sling.forkH;

    // --- Tạo khối gỗ ---
    blocks.clear();
    float base = groundY - 40;
    // Tháp 1
    blocks.emplace_back(W*0.55f,       base - 80, 40, 80);  // cột trái
    blocks.emplace_back(W*0.55f + 50,  base - 80, 40, 80);  // cột phải
    blocks.emplace_back(W*0.55f,       base - 120, 90, 40); // nóc
    // Tháp 2
    blocks.emplace_back(W*0.72f,       base - 80, 40, 80);
    blocks.emplace_back(W*0.72f + 50,  base - 80, 40, 80);
    blocks.emplace_back(W*0.72f,       base - 120, 90, 40);

    // --- Tạo heo ---
    pigs.clear();
    pigs.emplace_back(W*0.575f, base - 130, PigType::NORMAL); // trong tháp 1
    pigs.emplace_back(W*0.745f, base - 130, PigType::NORMAL); // trong tháp 2
    pigs.emplace_back(W*0.80f,  base - 18,  PigType::KING);   // heo vua ngoài
}

/* ============================================================
 *  Helper: tính điểm kéo bị giới hạn
 * ============================================================ */
std::pair<float,float> PlayScreen::clampedPull(float mx, float my) {
    float cx = slingX, cy = slingY - sling.forkH;
    float dx = mx - cx, dy = my - cy;
    float dist = sqrtf(dx*dx + dy*dy);
    if (dist > maxPull) {
        dx = dx/dist * maxPull;
        dy = dy/dist * maxPull;
    }
    return { cx+dx, cy+dy };
}

/* ============================================================
 *  handleEvent
 * ============================================================ */
void PlayScreen::handleEvent(const SDL_Event& e) {
    if (levelDone) {
        // Nhấn bất kỳ đâu sau khi xong → về menu
        if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) goMenu = true;
        return;
    }

    if (activeBird >= (int)birds.size()) return;
    Bird& b = birds[activeBird];
    if (b.state != BirdState::WAITING) return;

    if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        float mx = e.button.x + camX, my = e.button.y;
        // Kiểm tra click gần chim
        float dx = mx - b.x, dy = my - b.y;
        if (sqrtf(dx*dx+dy*dy) < b.radius + 15) {
            isDragging = true;
        }
    }

    if (e.type == SDL_EVENT_MOUSE_MOTION && isDragging) {
        auto [px, py] = clampedPull(e.motion.x + camX, e.motion.y);
        dragX = px; dragY = py;
        b.x = dragX; b.y = dragY;
    }

    if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && isDragging) {
        isDragging = false;
        // Tính vận tốc: ngược chiều kéo × lực
        float cx = slingX, cy = slingY - sling.forkH;
        float vx = (cx - b.x) * launchPow;
        float vy = (cy - b.y) * launchPow;
        b.launch(vx, vy);
    }
}

/* ============================================================
 *  checkCollisions
 * ============================================================ */
void PlayScreen::checkCollisions() {
    if (activeBird >= (int)birds.size()) return;
    Bird& b = birds[activeBird];
    if (b.state != BirdState::FLYING) return;

    // Chạm đất
    if (b.y + b.radius >= groundY) {
        b.state = BirdState::DEAD;
        birdLanded = true;
        landTimer  = 0;
        return;
    }

    // Chạm heo
    for (auto& p : pigs) {
        if (!p.isAlive) continue;
        float dx = b.x - p.x, dy = b.y - p.y;
        float dist = sqrtf(dx*dx + dy*dy);
        if (dist < b.radius + p.radius) {
            p.takeDamage(60.0f);
            b.state    = BirdState::DEAD;
            birdLanded = true;
            landTimer  = 0;
            return;
        }
    }

    // Chạm khối
    for (auto& bl : blocks) {
        if (!bl.isAlive) continue;
        if (b.x+b.radius > bl.x && b.x-b.radius < bl.x+bl.w &&
            b.y+b.radius > bl.y && b.y-b.radius < bl.y+bl.h) {
            bl.takeDamage(50.0f);
            // Kiểm tra heo đứng cạnh khối bị phá
            for (auto& p : pigs) {
                if (!p.isAlive) continue;
                float dx = p.x - (bl.x+bl.w/2);
                float dy = p.y - (bl.y+bl.h/2);
                if (sqrtf(dx*dx+dy*dy) < p.radius + 40)
                    p.takeDamage(30.0f);
            }
            b.state    = BirdState::DEAD;
            birdLanded = true;
            landTimer  = 0;
            return;
        }
    }
}

/* ============================================================
 *  nextBird - chuyển sang chim tiếp theo
 * ============================================================ */
void PlayScreen::nextBird() {
    activeBird++;
    birdLanded = false;
    landTimer  = 0;

    if (activeBird >= (int)birds.size()) {
        calcStars();
        return;
    }

    // Đưa chim tiếp theo lên ná, các chim sau tiến lên
    birds[activeBird].x = slingX;
    birds[activeBird].y = slingY - sling.forkH;
    birds[activeBird].state = BirdState::WAITING;

    for (int i = activeBird+1; i < (int)birds.size(); i++) {
        birds[i].x += 38.0f;
    }
}

/* ============================================================
 *  calcStars
 * ============================================================ */
void PlayScreen::calcStars() {
    int pigsAlive = 0;
    for (auto& p : pigs) if (p.isAlive) pigsAlive++;

    if (pigsAlive > 0) {
        stars = 0;  // còn heo → thua
    } else {
        // Đếm chim còn thừa (chưa dùng)
        int birdsLeft = 0;
        for (int i = activeBird; i < (int)birds.size(); i++) {
            if (birds[i].state == BirdState::WAITING) birdsLeft++;
        }
        if (birdsLeft > 0) stars = 3;
        else               stars = 2;
    }
    levelDone = true;
}

/* ============================================================
 *  update
 * ============================================================ */
void PlayScreen::update(float dt) {
    if (levelDone) return;

    // Cập nhật chim đang bay
    if (activeBird < (int)birds.size()) {
        birds[activeBird].update(dt, gravity);
        checkCollisions();

        // Đợi 1.5s rồi chuyển chim
        if (birdLanded) {
            landTimer += dt;
            if (landTimer >= 1.5f) nextBird();
        }
    }

    // Kiểm tra thắng sớm (hết heo)
    if (!levelDone) {
        bool allDead = true;
        for (auto& p : pigs) if (p.isAlive) { allDead=false; break; }
        if (allDead) calcStars();
    }

    // Kiểm tra thua (hết chim mà còn heo)
    if (!levelDone && activeBird >= (int)birds.size()) {
        calcStars();
    }
}

/* ============================================================
 *  drawBackground
 * ============================================================ */
void PlayScreen::drawBackground() {
    // Bầu trời gradient
    for (int i = 0; i < H; i++) {
        float t = (float)i/H;
        setColor(ren, Color((Uint8)(100+t*40),(Uint8)(170+t*30),(Uint8)(255-t*80)));
        SDL_RenderLine(ren, 0,i,W,i);
    }
    // Núi xa
    for (int mx = -((int)camX%200); mx < W+200; mx += 200) {
        float mh = 120;
        setColor(ren, Color(150,180,140,180));
        for (float bx = mx; bx < mx+200; bx++) {
            float frac = (bx-mx)/200.0f;
            float mY   = groundY - mh * sinf(frac * 3.14159f);
            SDL_RenderLine(ren, bx, mY, bx, groundY);
        }
    }
}

void PlayScreen::drawGround() {
    fillRect(ren, 0, groundY,      W, H-groundY,      Color(80,160,40));
    fillRect(ren, 0, groundY+30,   W, H-groundY-30,   Color(110,70,30));
    // Cỏ
    for (int gx = -((int)camX%30); gx < W; gx += 30) {
        float gh = 8;
        setColor(ren, Color(60,140,30));
        SDL_RenderLine(ren, gx, groundY, gx+4, groundY-gh);
        SDL_RenderLine(ren, gx+15, groundY, gx+11, groundY-gh*0.8f);
    }
}

/* ============================================================
 *  drawHUD - thanh chim còn lại
 * ============================================================ */
void PlayScreen::drawHUD() {
    // Đếm chim còn lại
    int remaining = 0;
    for (int i = activeBird; i < (int)birds.size(); i++)
        if (birds[i].state == BirdState::WAITING) remaining++;

    float sc = H * 0.004f;
    std::string txt = "BIRDS: " + std::to_string(remaining);
    drawText(ren, txt, 20, 20, sc, Color(255,255,255));

    // Vẽ icon chim nhỏ
    for (int i = 0; i < remaining; i++) {
        fillCircle(ren, 150 + i*28.0f, 28, 10, Color(220,50,50));
    }

    // ESC hint
    drawText(ren, "ESC: MENU", W - 160, 20, sc*0.8f, Color(255,255,255,160));
}

/* ============================================================
 *  drawStarResult - màn hình kết quả
 * ============================================================ */
void PlayScreen::drawStarResult() {
    // Overlay tối
    fillRect(ren, 0, 0, W, H, Color(0,0,0,160));

    // Panel
    float pw = W*0.5f, ph = H*0.45f;
    float px = (W-pw)/2, py = (H-ph)/2;
    fillRect(ren, px+6, py+6, pw, ph, Color(0,0,0,100));
    fillRect(ren, px, py, pw, ph, Color(30,60,120));
    drawRect(ren, px, py, pw, ph, Color(255,200,0), 3);

    float sc = H*0.012f;
    if (stars == 0) {
        // GAME OVER
        std::string txt = "GAME OVER";
        drawText(ren, txt, (W-textWidth(txt,sc))/2, py+ph*0.2f, sc, Color(255,80,80));
        std::string txt2 = "PIGS SURVIVED!";
        float sc2 = H*0.006f;
        drawText(ren, txt2, (W-textWidth(txt2,sc2))/2, py+ph*0.42f, sc2, Color(255,180,180));
    } else {
        std::string txt = (stars==3) ? "LEVEL CLEAR!" : "LEVEL CLEAR";
        drawText(ren, txt, (W-textWidth(txt,sc))/2, py+ph*0.12f, sc, Color(255,220,0));

        // Vẽ sao
        float starY  = py + ph*0.42f;
        float starGap= pw * 0.28f;
        float starCX = px + pw/2;
        for (int i = 0; i < 3; i++) {
            float sx = starCX + (i-1)*starGap;
            bool filled = (i < stars);
            // Sao đơn giản = vòng tròn vàng
            fillCircle(ren, sx, starY, 28, filled ? Color(255,210,0) : Color(80,80,80));
            drawCircle(ren, sx, starY, 28, Color(200,150,0), 2);
            drawText(ren, filled?"*":" ", sx-6, starY-12, 4, Color(255,255,255));
        }
    }

    float sc3 = H*0.005f;
    std::string hint = "CLICK ANYWHERE TO MENU";
    drawText(ren, hint, (W-textWidth(hint,sc3))/2, py+ph*0.82f, sc3, Color(200,200,200));
}

/* ============================================================
 *  draw
 * ============================================================ */
void PlayScreen::draw() {
    drawBackground();
    drawGround();

    // Blocks
    for (auto& bl : blocks) bl.draw(ren);

    // Heo
    float time = SDL_GetTicks() / 1000.0f;
    for (auto& p : pigs) p.draw(ren, time);

    // Ná
    bool dragging = isDragging && activeBird < (int)birds.size()
                    && birds[activeBird].state == BirdState::WAITING;
    float bx = (activeBird < (int)birds.size()) ? birds[activeBird].x : slingX;
    float by = (activeBird < (int)birds.size()) ? birds[activeBird].y : slingY - sling.forkH;
    sling.draw(ren, bx, by, dragging);

    // Chim hàng chờ + chim đang bay
    for (int i = (int)birds.size()-1; i >= 0; i--) {
        if (birds[i].state != BirdState::DEAD)
            birds[i].draw(ren, time);
    }

    drawHUD();

    if (levelDone) drawStarResult();
}

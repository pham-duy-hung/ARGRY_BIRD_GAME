#include "Entity.h"

// --- Lớp Button ---
Button::Button(float x,float y,float w,float h,const std::string& lbl,
       Color bg, Color hov, Color txt, Color brd)
    : x(x),y(y),w(w),h(h),label(lbl),
      bgColor(bg),hoverColor(hov),textColor(txt),borderColor(brd){}

void Button::reposition(float nx,float ny,float nw,float nh){
    x=nx; y=ny; w=nw; h=nh;
}

bool Button::contains(float mx, float my){
    return mx>=x && mx<=x+w && my>=y && my<=y+h;
}

void Button::update(float mx, float my){
    hovered = visible && contains(mx,my);
}

void Button::draw(SDL_Renderer* ren){
    if(!visible) return;
    Color bg = hovered ? hoverColor : bgColor;

    fillRect(ren, x+4, y+4, w, h, Color(0,0,0,80));
    fillRect(ren, x, y, w, h, bg);
    drawRect(ren, x, y, w, h, borderColor, 3);
    fillRect(ren, x+3, y+3, w-6, h*0.3f, Color(255,255,255,40));

    float scale = h * 0.01f;
    if(scale < 2) scale = 2;
    float tw = textWidth(label, scale);
    float tx = x + (w - tw) / 2;
    float ty = y + (h - 7*scale) / 2;
    drawText(ren, label, tx, ty, scale, textColor);
}

bool Button::clicked(float mx, float my){ 
    return visible && contains(mx,my); 
}

// --- Lớp Cloud ---
Cloud::Cloud(float x,float y,float spd,float sz):x(x),y(y),speed(spd),size(sz){}

void Cloud::update(float dt, float W){
    x += speed * dt;
    if(x > W + size*2) x = -size*2;
}

void Cloud::draw(SDL_Renderer* ren){
    Color white(240,240,255,200);
    fillCircle(ren,x,             y,            size*0.6f, white);
    fillCircle(ren,x+size*0.5f,  y-size*0.2f,  size*0.7f, white);
    fillCircle(ren,x+size,        y,            size*0.5f, white);
    fillCircle(ren,x+size*1.4f,  y+size*0.1f,  size*0.4f, white);
}

// --- Lớp Bird ---
Bird::Bird(float x,float y,float spd):x(x),y(y),speed(spd){}

void Bird::update(float dt, float W){
    x += speed * dt;
    if(x > W+50) x = -50;
}

void Bird::draw(SDL_Renderer* ren, float t){
    float bob = sinf(t*3 + x*0.01f)*4;
    float cx=x, cy=y+bob;
    
    fillCircle(ren,cx,cy,18,Color(220,50,50));
    fillCircle(ren,cx+4,cy+6,10,Color(240,200,150));
    fillCircle(ren,cx+8,cy-6,5,Color(255,255,255));
    fillCircle(ren,cx+10,cy-6,3,Color(20,20,20));
    setColor(ren,Color(80,40,20));
    SDL_RenderLine(ren,cx+5,cy-12,cx+14,cy-9);
    fillCircle(ren,cx+14,cy-2,4,Color(255,180,0));
    fillCircle(ren,cx-2,cy-16,5,Color(190,30,30));
    fillCircle(ren,cx+3,cy-19,4,Color(210,40,40));
}

// --- PigDeco ---
PigDeco::PigDeco(float x, float y, float spd, float off)
    : x(x), y(y), speed(spd), offset(off) {}

void PigDeco::update(float dt, float W){
    x += speed * dt;
    if(x > W + 50) x = -50;
}

void PigDeco::draw(SDL_Renderer* ren, float t){
    float bob = sinf(t*3 + x*0.01f)*4;  // cùng tần số với Bird
    float cx = x, cy = y + bob;
    float R = 14.0f;

    // Thân
    fillCircle(ren, cx, cy, R,       Color(80,  170, 35));
    fillCircle(ren, cx, cy, R*0.85f, Color(110, 205, 55));

    // Tai
    fillCircle(ren, cx - R*0.65f, cy - R*0.70f, R*0.22f, Color(80, 170, 35));
    fillCircle(ren, cx + R*0.65f, cy - R*0.70f, R*0.22f, Color(80, 170, 35));

    // Mũi
    fillCircle(ren, cx, cy + R*0.18f, R*0.38f, Color(100, 190, 50));
    fillCircle(ren, cx - R*0.16f, cy + R*0.26f, R*0.08f, Color(50, 110, 20));
    fillCircle(ren, cx + R*0.16f, cy + R*0.26f, R*0.08f, Color(50, 110, 20));

    // Mắt
    float eyeY  = cy - R*0.15f;
    float eyeOX = R * 0.35f;
    fillCircle(ren, cx - eyeOX, eyeY, R*0.22f, Color(255,255,255));
    fillCircle(ren, cx + eyeOX, eyeY, R*0.22f, Color(255,255,255));
    fillCircle(ren, cx - eyeOX + R*0.05f, eyeY, R*0.11f, Color(15,15,15));
    fillCircle(ren, cx + eyeOX + R*0.05f, eyeY, R*0.11f, Color(15,15,15));

    // Lông mày tức giận
    setColor(ren, Color(40, 100, 15));
    SDL_RenderLine(ren,
        cx - eyeOX - R*0.18f, eyeY - R*0.30f,
        cx - eyeOX + R*0.15f, eyeY - R*0.42f);
    SDL_RenderLine(ren,
        cx + eyeOX - R*0.15f, eyeY - R*0.42f,
        cx + eyeOX + R*0.18f, eyeY - R*0.30f);
}

// --- Lớp Pig ---
Pig::Pig(float x, float y, PigType t) : x(x), y(y), type(t) {
    if (type == PigType::KING) {
        radius = 30.0f;
        hp     = 150.0f;
    } else {
        radius = 18.0f;
        hp     = 50.0f;
    }
}

void Pig::takeDamage(float dmg) {
    hp -= dmg;
    if (hp <= 0) isAlive = false;
}

void Pig::draw(SDL_Renderer* ren, float time) {
    if (!isAlive) return;

    float R = radius + sinf(time * 5.0f) * 0.3f; // Thở nhẹ

    // 1. Bóng đổ
    fillCircle(ren, x+3, y+3, R, Color(0,0,0,50));

    // 2. Thân (lớp ngoài đậm hơn → lớp trong sáng hơn)
    fillCircle(ren, x, y, R,       Color(80,  170, 35));   // viền thân
    fillCircle(ren, x, y, R*0.88f, Color(110, 205, 55));   // thân chính
    fillCircle(ren, x, y, R*0.70f, Color(130, 220, 70));   // vùng sáng giữa

    // 3. Tai (2 cục nhỏ hai bên đỉnh đầu)
    fillCircle(ren, x - R*0.65f, y - R*0.75f, R*0.22f, Color(80, 170, 35));
    fillCircle(ren, x + R*0.65f, y - R*0.75f, R*0.22f, Color(80, 170, 35));

    // 4. Mũi (hình oval, hơi thấp hơn giữa mặt)
    float nY = y + R * 0.15f;
    fillCircle(ren, x,          nY,          R * 0.42f, Color(100, 190, 50));  // oval mũi
    fillCircle(ren, x - R*0.18f, nY + R*0.08f, R*0.09f, Color(50, 110, 20));  // lỗ mũi trái
    fillCircle(ren, x + R*0.18f, nY + R*0.08f, R*0.09f, Color(50, 110, 20));  // lỗ mũi phải

    // 5. Mắt
    float eyeY  = y - R * 0.18f;
    float eyeOX = R * 0.36f;

    // Lòng trắng
    fillCircle(ren, x - eyeOX, eyeY, R*0.23f, Color(255,255,255));
    fillCircle(ren, x + eyeOX, eyeY, R*0.23f, Color(255,255,255));
    // Tròng đen
    fillCircle(ren, x - eyeOX + R*0.05f, eyeY, R*0.12f, Color(15,15,15));
    fillCircle(ren, x + eyeOX + R*0.05f, eyeY, R*0.12f, Color(15,15,15));
    // Ánh sáng mắt
    fillCircle(ren, x - eyeOX + R*0.10f, eyeY - R*0.08f, R*0.05f, Color(255,255,255,200));
    fillCircle(ren, x + eyeOX + R*0.10f, eyeY - R*0.08f, R*0.05f, Color(255,255,255,200));

    // 6. Lông mày tức giận (nghiêng vào trong)
    setColor(ren, Color(40, 100, 15));
    SDL_RenderLine(ren,
        x - eyeOX - R*0.20f, eyeY - R*0.32f,
        x - eyeOX + R*0.18f, eyeY - R*0.44f);
    SDL_RenderLine(ren,
        x - eyeOX - R*0.20f, eyeY - R*0.28f,  // đường thứ 2 dày hơn
        x - eyeOX + R*0.18f, eyeY - R*0.40f);

    SDL_RenderLine(ren,
        x + eyeOX - R*0.18f, eyeY - R*0.44f,
        x + eyeOX + R*0.20f, eyeY - R*0.32f);
    SDL_RenderLine(ren,
        x + eyeOX - R*0.18f, eyeY - R*0.40f,
        x + eyeOX + R*0.20f, eyeY - R*0.28f);

    // 7. Vương miện (chỉ KING)
    if (type == PigType::KING) {
        float cw  = R * 1.5f;
        float ch  = R * 0.50f;
        float cxL = x - cw / 2;
        float cyB = y - R * 1.0f;  // đáy vương miện (ngay trên đầu)

        // Đế vương miện
        fillRect(ren, cxL,   cyB - ch, cw,   ch,   Color(255, 210,  0));
        fillRect(ren, cxL+2, cyB - ch + 2, cw-4, ch*0.4f, Color(255, 235, 80)); // highlight
        drawRect(ren, cxL,   cyB - ch, cw,   ch,   Color(200, 155,  0), 2);

        // 3 chóp nhọn
        float spW  = cw * 0.22f;
        float spH  = ch * 0.85f;
        float spX[3] = { cxL, cxL + cw*0.39f, cxL + cw*0.78f };
        for (int i = 0; i < 3; i++) {
            fillRect(ren, spX[i], cyB - ch - spH, spW, spH, Color(255, 210, 0));
            drawRect(ren, spX[i], cyB - ch - spH, spW, spH, Color(200, 155, 0), 1);
            // Ngọc đỏ đỉnh chóp
            fillCircle(ren, spX[i] + spW/2, cyB - ch - spH, spW*0.42f, Color(210, 20, 50));
            fillCircle(ren, spX[i] + spW/2 + spW*0.08f, cyB - ch - spH - spW*0.1f,
                       spW*0.15f, Color(255,120,140,180)); // ánh sáng ngọc
        }

        // Viên ngọc xanh giữa đế
        fillCircle(ren, x, cyB - ch*0.5f, ch*0.28f, Color(0, 180, 220));
        fillCircle(ren, x + ch*0.06f, cyB - ch*0.55f, ch*0.10f, Color(180, 240, 255, 180));
    }
}
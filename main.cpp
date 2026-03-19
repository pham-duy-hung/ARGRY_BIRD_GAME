/*
 * ============================================================
 *  ANGRY BIRDS - Menu chinh (OOP, SDL3)
 *  Build: g++ main.cpp -o main.exe -IC:/msys64/mingw64/include
 *         -LC:/msys64/mingw64/lib -lSDL3 -mwindows
 * ============================================================
 */

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <cmath>
#include <string>
#include <vector>

/* ============================================================
 *  Cau truc mau
 * ============================================================ */
struct Color {
    Uint8 r, g, b, a;
    Color(Uint8 r=255,Uint8 g=255,Uint8 b=255,Uint8 a=255):r(r),g(g),b(b),a(a){}
};

/* ============================================================
 *  Tien ich ve hinh
 * ============================================================ */
void setColor(SDL_Renderer* ren, Color c) {
    SDL_SetRenderDrawColor(ren, c.r, c.g, c.b, c.a);
}

void fillRect(SDL_Renderer* ren, float x, float y, float w, float h, Color c) {
    setColor(ren, c);
    SDL_FRect r{x, y, w, h};
    SDL_RenderFillRect(ren, &r);
}

void drawRect(SDL_Renderer* ren, float x, float y, float w, float h, Color c, float thick=2) {
    setColor(ren, c);
    for(int i=0;i<(int)thick;i++){
        SDL_FRect r{x+i, y+i, w-2*i, h-2*i};
        SDL_RenderRect(ren, &r);
    }
}

void fillCircle(SDL_Renderer* ren, float cx, float cy, float rad, Color c) {
    setColor(ren, c);
    for(float dy = -rad; dy <= rad; dy++) {
        float dx = sqrtf(rad*rad - dy*dy);
        SDL_RenderLine(ren, cx-dx, cy+dy, cx+dx, cy+dy);
    }
}

/* Ve chu don gian bang pixel (bitmap font 5x7) */
void drawChar(SDL_Renderer* ren, char ch, float x, float y, float scale, Color c) {
    /* 5x7 bitmap cho cac ki tu co ban */
    static const Uint8 font[][7] = {
        /* A */ {0x0E,0x11,0x11,0x1F,0x11,0x11,0x00},
        /* B */ {0x1E,0x11,0x11,0x1E,0x11,0x1E,0x00},
        /* C */ {0x0E,0x11,0x10,0x10,0x11,0x0E,0x00},
        /* D */ {0x1E,0x11,0x11,0x11,0x11,0x1E,0x00},
        /* E */ {0x1F,0x10,0x10,0x1E,0x10,0x1F,0x00},
        /* F */ {0x1F,0x10,0x10,0x1E,0x10,0x10,0x00},
        /* G */ {0x0E,0x11,0x10,0x17,0x11,0x0E,0x00},
        /* H */ {0x11,0x11,0x11,0x1F,0x11,0x11,0x00},
        /* I */ {0x0E,0x04,0x04,0x04,0x04,0x0E,0x00},
        /* J */ {0x07,0x02,0x02,0x02,0x12,0x0C,0x00},
        /* K */ {0x11,0x12,0x14,0x18,0x14,0x13,0x00},
        /* L */ {0x10,0x10,0x10,0x10,0x10,0x1F,0x00},
        /* M */ {0x11,0x1B,0x15,0x11,0x11,0x11,0x00},
        /* N */ {0x11,0x19,0x15,0x13,0x11,0x11,0x00},
        /* O */ {0x0E,0x11,0x11,0x11,0x11,0x0E,0x00},
        /* P */ {0x1E,0x11,0x11,0x1E,0x10,0x10,0x00},
        /* Q */ {0x0E,0x11,0x11,0x15,0x12,0x0D,0x00},
        /* R */ {0x1E,0x11,0x11,0x1E,0x14,0x13,0x00},
        /* S */ {0x0F,0x10,0x10,0x0E,0x01,0x1E,0x00},
        /* T */ {0x1F,0x04,0x04,0x04,0x04,0x04,0x00},
        /* U */ {0x11,0x11,0x11,0x11,0x11,0x0E,0x00},
        /* V */ {0x11,0x11,0x11,0x11,0x0A,0x04,0x00},
        /* W */ {0x11,0x11,0x15,0x15,0x1B,0x11,0x00},
        /* X */ {0x11,0x0A,0x04,0x04,0x0A,0x11,0x00},
        /* Y */ {0x11,0x11,0x0A,0x04,0x04,0x04,0x00},
        /* Z */ {0x1F,0x02,0x04,0x08,0x10,0x1F,0x00},
        /* 0 */ {0x0E,0x13,0x15,0x19,0x11,0x0E,0x00},
        /* 1 */ {0x04,0x0C,0x04,0x04,0x04,0x0E,0x00},
        /* 2 */ {0x0E,0x11,0x02,0x04,0x08,0x1F,0x00},
        /* 3 */ {0x1F,0x02,0x06,0x02,0x11,0x0E,0x00},
        /* 4 */ {0x02,0x06,0x0A,0x1F,0x02,0x02,0x00},
        /* 5 */ {0x1F,0x10,0x1E,0x01,0x11,0x0E,0x00},
        /* 6 */ {0x06,0x08,0x10,0x1E,0x11,0x0E,0x00},
        /* 7 */ {0x1F,0x01,0x02,0x04,0x08,0x08,0x00},
        /* 8 */ {0x0E,0x11,0x11,0x0E,0x11,0x0E,0x00},
        /* 9 */ {0x0E,0x11,0x0F,0x01,0x02,0x0C,0x00},
        /* : */ {0x00,0x04,0x00,0x00,0x04,0x00,0x00},
        /* ! */ {0x04,0x04,0x04,0x04,0x00,0x04,0x00},
        /* ? */ {0x0E,0x11,0x02,0x04,0x00,0x04,0x00},
        /*   */ {0x00,0x00,0x00,0x00,0x00,0x00,0x00},
        /* - */ {0x00,0x00,0x1F,0x00,0x00,0x00,0x00},
        /* . */ {0x00,0x00,0x00,0x00,0x00,0x04,0x00},
    };

    int idx = -1;
    if(ch>='A'&&ch<='Z') idx=ch-'A';
    else if(ch>='a'&&ch<='z') idx=ch-'a';
    else if(ch>='0'&&ch<='9') idx=26+(ch-'0');
    else if(ch==':') idx=36;
    else if(ch=='!') idx=37;
    else if(ch=='?') idx=38;
    else if(ch==' ') idx=39;
    else if(ch=='-') idx=40;
    else if(ch=='.') idx=41;
    if(idx<0) return;

    setColor(ren, c);
    for(int row=0;row<7;row++){
        for(int col=0;col<5;col++){
            if(font[idx][row] & (0x10>>col)){
                SDL_FRect px{x+col*scale, y+row*scale, scale, scale};
                SDL_RenderFillRect(ren, &px);
            }
        }
    }
}

void drawText(SDL_Renderer* ren, const std::string& s, float x, float y, float scale, Color c) {
    float cx = x;
    for(char ch : s){
        drawChar(ren, ch, cx, y, scale, c);
        cx += 6*scale;
    }
}

float textWidth(const std::string& s, float scale){ return s.size()*6*scale; }

/* ============================================================
 *  Class Button
 * ============================================================ */
class Button {
public:
    float x, y, w, h;
    std::string label;
    Color bgColor, hoverColor, textColor, borderColor;
    bool hovered = false;
    bool visible = true;

    Button(float x,float y,float w,float h,const std::string& lbl,
           Color bg, Color hov, Color txt, Color brd)
        : x(x),y(y),w(w),h(h),label(lbl),
          bgColor(bg),hoverColor(hov),textColor(txt),borderColor(brd){}

    void reposition(float nx,float ny,float nw,float nh){
        x=nx; y=ny; w=nw; h=nh;
    }

    bool contains(float mx, float my){
        return mx>=x && mx<=x+w && my>=y && my<=y+h;
    }

    void update(float mx, float my){
        hovered = visible && contains(mx,my);
    }

    void draw(SDL_Renderer* ren){
        if(!visible) return;
        Color bg = hovered ? hoverColor : bgColor;

        /* Bong */
        fillRect(ren, x+4, y+4, w, h, Color(0,0,0,80));
        /* Than nut */
        fillRect(ren, x, y, w, h, bg);
        /* Vien */
        drawRect(ren, x, y, w, h, borderColor, 3);
        /* Highlight tren */
        fillRect(ren, x+3, y+3, w-6, h*0.3f, Color(255,255,255,40));

        float scale = h * 0.01f;
        if(scale < 2) scale = 2;
        float tw = textWidth(label, scale);
        float tx = x + (w - tw) / 2;
        float ty = y + (h - 7*scale) / 2;
        drawText(ren, label, tx, ty, scale, textColor);
    }

    bool clicked(float mx, float my){ return visible && contains(mx,my); }
};

/* ============================================================
 *  Class Cloud (may bay trang tri)
 * ============================================================ */
struct Cloud {
    float x, y, speed, size;
    Cloud(float x,float y,float spd,float sz):x(x),y(y),speed(spd),size(sz){}
    void update(float dt, float W){
        x += speed * dt;
        if(x > W + size*2) x = -size*2;
    }
    void draw(SDL_Renderer* ren){
        Color white(240,240,255,200);
        fillCircle(ren,x,        y,        size*0.6f, white);
        fillCircle(ren,x+size*0.5f, y-size*0.2f, size*0.7f, white);
        fillCircle(ren,x+size,   y,        size*0.5f, white);
        fillCircle(ren,x+size*1.4f,y+size*0.1f,size*0.4f,white);
    }
};

/* ============================================================
 *  Class Bird (con chim trang tri bay tren menu)
 * ============================================================ */
struct BirdDeco {
    float x, y, speed;
    BirdDeco(float x,float y,float spd):x(x),y(y),speed(spd){}
    void update(float dt, float W){
        x += speed * dt;
        if(x > W+50) x = -50;
    }
    void draw(SDL_Renderer* ren, float t){
        float bob = sinf(t*3 + x*0.01f)*4;
        float cx=x, cy=y+bob;
        /* Than */
        fillCircle(ren,cx,cy,18,Color(220,50,50));
        /* Bung */
        fillCircle(ren,cx+4,cy+6,10,Color(240,200,150));
        /* Mat */
        fillCircle(ren,cx+8,cy-6,5,Color(255,255,255));
        fillCircle(ren,cx+10,cy-6,3,Color(20,20,20));
        /* Long may */
        setColor(ren,Color(80,40,20));
        SDL_RenderLine(ren,cx+5,cy-12,cx+14,cy-9);
        /* Mo */
        fillCircle(ren,cx+14,cy-2,4,Color(255,180,0));
        /* Long dinh */
        fillCircle(ren,cx-2,cy-16,5,Color(190,30,30));
        fillCircle(ren,cx+3,cy-19,4,Color(210,40,40));
    }
};

/* ============================================================
 *  Enum GameState
 * ============================================================ */
enum class GameState { MENU, GUIDE, PLAYING, GAMEOVER };

/* ============================================================
 *  Class MenuScreen
 * ============================================================ */
class MenuScreen {
    SDL_Renderer* ren;
    int W, H;
    float time = 0;
    int highScore = 0;

    /* Nut */
    Button btnPlay, btnGuide, btnQuit;

    /* Trang tri */
    std::vector<Cloud> clouds;
    std::vector<BirdDeco> birds;

    /* Hieu ung title rung */
    float titleBounce = 0;

public:
    GameState nextState = GameState::MENU;
    bool shouldQuit = false;

    MenuScreen(SDL_Renderer* r, int w, int h)
        : ren(r), W(w), H(h),
          btnPlay (0,0,0,0,"PLAY",
              Color(60,180,60),Color(80,220,80),Color(255,255,255),Color(20,120,20)),
          btnGuide(0,0,0,0,"GUIDE",
              Color(60,120,200),Color(80,160,240),Color(255,255,255),Color(20,60,160)),
          btnQuit (0,0,0,0,"QUIT",
              Color(200,60,60),Color(240,80,80),Color(255,255,255),Color(140,20,20))
    {
        repositionButtons();
        /* Tao may */
        clouds.push_back(Cloud(100, H*0.12f, 30, 40));
        clouds.push_back(Cloud(400, H*0.08f, 20, 55));
        clouds.push_back(Cloud(650, H*0.15f, 25, 35));
        clouds.push_back(Cloud(900, H*0.10f, 18, 45));
        /* Tao chim trang tri */
        birds.push_back(BirdDeco(-50, H*0.25f, 60));
        birds.push_back(BirdDeco(-200, H*0.35f, 45));
    }

    void repositionButtons(){
        float bw = W * 0.28f;
        float bh = H * 0.10f;
        float bx = (W - bw) / 2;
        float by1 = H * 0.55f;
        float gap = H * 0.13f;
        btnPlay .reposition(bx, by1,        bw, bh);
        btnGuide.reposition(bx, by1+gap,    bw, bh);
        btnQuit .reposition(bx, by1+gap*2,  bw, bh);
    }

    void resize(int w, int h){
        W=w; H=h;
        repositionButtons();
        /* Reset may theo kich thuoc moi */
        for(auto& c:clouds) c.y = c.y/H * h;
    }

    void handleEvent(const SDL_Event& e){
        if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
            float mx=e.button.x, my=e.button.y;
            if(btnPlay.clicked(mx,my))  nextState = GameState::PLAYING;
            if(btnGuide.clicked(mx,my)) nextState = GameState::GUIDE;
            if(btnQuit.clicked(mx,my))  shouldQuit = true;
        }
        if(e.type == SDL_EVENT_MOUSE_MOTION){
            float mx=e.motion.x, my=e.motion.y;
            btnPlay.update(mx,my);
            btnGuide.update(mx,my);
            btnQuit.update(mx,my);
        }
    }

    void update(float dt){
        time += dt;
        titleBounce = sinf(time*2) * 6;
        for(auto& c:clouds) c.update(dt, W);
        for(auto& b:birds)  b.update(dt, W);
    }

    void drawBackground(){
        /* Bau troi gradient gia lap bang nhieu dai */
        for(int i=0;i<H;i++){
            float t = (float)i/H;
            Uint8 r = (Uint8)(100 + t*60);
            Uint8 g = (Uint8)(160 + t*40);
            Uint8 b = (Uint8)(240 - t*60);
            setColor(ren, Color(r,g,b));
            SDL_RenderLine(ren, 0,i,W,i);
        }
        /* Mat dat */
        fillRect(ren,0,H*0.88f,W,H*0.12f, Color(80,160,40));
        fillRect(ren,0,H*0.91f,W,H*0.09f, Color(110,70,30));
        /* Co */
        for(int gx=0;gx<W;gx+=30){
            float gh = 8 + sinf(gx*0.3f+time)*4;
            setColor(ren,Color(60,140,30));
            SDL_RenderLine(ren,gx,H*0.88f,gx+5,H*0.88f-gh);
            SDL_RenderLine(ren,gx+15,H*0.88f,gx+10,H*0.88f-gh*0.8f);
        }
    }

    void drawTitle(){
        /* Khung title */
        float tw = W * 0.5f;
        float th = H * 0.11f;
        float tx = (W-tw)/2;
        float ty = H*0.08f + titleBounce;

        /* Bong */
        fillRect(ren,tx+6,ty+6,tw,th,Color(0,0,0,80));
        /* Nen */
        fillRect(ren,tx,ty,tw,th,Color(220,80,20));
        drawRect(ren,tx,ty,tw,th,Color(255,200,0),4);
        /* Highlight */
        fillRect(ren,tx+4,ty+4,tw-8,th*0.35f,Color(255,255,255,50));

        /* Chu ANGRY */
        float sc1 = H * 0.01f;
        std::string lbl1 = "ANGRY";
        float w1 = textWidth(lbl1, sc1);
        drawText(ren,lbl1,(W-w1)/2 - W*0.12f, ty+th*0.1f, sc1, Color(255,240,0));

        /* Chu BIRDS */
        float sc2 = H * 0.01f;
        std::string lbl2 = "BIRDS";
        float w2 = textWidth(lbl2, sc2);
        drawText(ren,lbl2,(W-w2)/2 + W*0.12f, ty+th*0.1f, sc2, Color(255,255,255));
    }

    void drawHighScore(){
        float sc = H * 0.01f;
        std::string label = "BEST SCORE: " + std::to_string(highScore);
        float lw = textWidth(label,sc);
        float bx = (W-lw)/2 - 20;
        float by = H * 0.34f;
        float bw2 = lw + 40;
        float bh2 = sc*7 + 20;

        fillRect(ren,bx+3,by+3,bw2,bh2,Color(0,0,0,60));
        fillRect(ren,bx,by,bw2,bh2,Color(0,0,0,100));
        drawRect(ren,bx,by,bw2,bh2,Color(255,200,0),2);

        drawText(ren,label,bx+20,by+8,sc,Color(255,220,100));
    }

    void drawVersion(){
        float sc = H*0.003f;
        drawText(ren,"V 1.0",W*0.1f,H*0.97f,sc,Color(255,255,255,120));
        std::string res = std::to_string(W)+"X"+std::to_string(H);
        float rw = textWidth(res,sc);
        drawText(ren,res,W-rw-W*0.1f,H*0.97f,sc,Color(255,255,255,120));
    }

    void draw(){
        drawBackground();
        for(auto& c:clouds) c.draw(ren);
        for(auto& b:birds)  b.draw(ren,time);
        drawTitle();
        drawHighScore();
        btnPlay.draw(ren);
        btnGuide.draw(ren);
        btnQuit.draw(ren);
        drawVersion();
    }

    void setHighScore(int s){ highScore=s; }
};

/* ============================================================
 *  Class GuideScreen
 * ============================================================ */
class GuideScreen {
    SDL_Renderer* ren;
    int W, H;
    Button btnBack;
public:
    bool goBack = false;

    GuideScreen(SDL_Renderer* r, int w, int h)
        : ren(r), W(w), H(h),
          btnBack(0,0,0,0,"BACK",
              Color(200,120,40),Color(240,160,60),Color(255,255,255),Color(140,60,10))
    { reposition(); }

    void reposition(){
        btnBack.reposition(W*0.38f, H*0.86f, W*0.24f, H*0.09f);
    }

    void resize(int w, int h){ W=w; H=h; reposition(); }

    void handleEvent(const SDL_Event& e){
        if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN){
            if(btnBack.clicked(e.button.x,e.button.y)) goBack=true;
        }
        if(e.type==SDL_EVENT_MOUSE_MOTION)
            btnBack.update(e.motion.x,e.motion.y);
    }

    void draw(){
        /* Nen */
        fillRect(ren,0,0,W,H,Color(20,30,60));
        /* Panel */
        float pw=W*0.8f, ph=H*0.78f;
        float px=(W-pw)/2, py=H*0.05f;
        fillRect(ren,px+5,py+5,pw,ph,Color(0,0,0,80));
        fillRect(ren,px,py,pw,ph,Color(30,50,100));
        drawRect(ren,px,py,pw,ph,Color(255,200,0),3);

        /* Tieu de */
        float sc=H*0.015f;
        std::string title="HOW TO PLAY";
        drawText(ren,title,(W-textWidth(title,sc))/2,py+H*0.03f,sc,Color(255,220,0));

        /* Noi dung huong dan */
        float lsc=H*0.005f;
        float lx=px+pw*0.07f;
        float ly=py+H*0.13f;
        float gap=H*0.078f;

        struct Line{ std::string txt; Color col; };
        std::vector<Line> lines={
            {"- DRAG bird on sling to aim",    Color(255,255,200)},
            {"- RELEASE to launch",            Color(255,255,200)},
            {"- HIT pigs to score points",     Color(200,255,200)},
            {"- DESTROY blocks for bonus",     Color(200,255,200)},
            {"- Each bird: 1000 pts",          Color(200,220,255)},
            {"- Leftover birds: 5000 pts each",Color(200,220,255)},
            {"- Clear all pigs to WIN",        Color(255,200,200)},
        };

        for(int i=0;i<(int)lines.size();i++){
            /* Bullet */
            fillCircle(ren, lx-lsc, ly+i*gap+lsc*3.5f, lsc*0.6f, Color(255,200,0));
            drawText(ren, lines[i].txt, lx, ly+i*gap, lsc, lines[i].col);
        }

        btnBack.draw(ren);
    }
};

/* ============================================================
 *  Class Game (quan ly toan bo)
 * ============================================================ */
class Game {
    SDL_Window*   win = nullptr;
    SDL_Renderer* ren = nullptr;
    int W, H;
    bool running = true;
    GameState state = GameState::MENU;

    MenuScreen*  menu  = nullptr;
    GuideScreen* guide = nullptr;

    Uint64 lastTick = 0;

public:
    Game(int w=800, int h=600): W(w), H(h){}

    bool init(){
        SDL_Init(SDL_INIT_VIDEO);
        win = SDL_CreateWindow("Angry Birds",W,H,SDL_WINDOW_RESIZABLE);
        if(!win) return false;
        ren = SDL_CreateRenderer(win, nullptr);
        if(!ren) return false;
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);

        menu  = new MenuScreen(ren,W,H);
        guide = new GuideScreen(ren,W,H);
        lastTick = SDL_GetTicks();
        return true;
    }

    void handleEvents(){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_EVENT_QUIT) running=false;

            if(e.type==SDL_EVENT_WINDOW_RESIZED){
                W=e.window.data1;
                H=e.window.data2;
                menu->resize(W,H);
                guide->resize(W,H);
            }

            if(state==GameState::MENU)  menu->handleEvent(e);
            if(state==GameState::GUIDE) guide->handleEvent(e);
        }
    }

    void update(){
        Uint64 now = SDL_GetTicks();
        float dt = (now - lastTick) / 1000.0f;
        lastTick = now;

        if(state==GameState::MENU){
            menu->update(dt);
            if(menu->shouldQuit) running=false;
            if(menu->nextState != GameState::MENU){
                state = menu->nextState;
                menu->nextState = GameState::MENU;
            }
        }
        if(state==GameState::GUIDE){
            if(guide->goBack){
                state=GameState::MENU;
                guide->goBack=false;
            }
        }
        /* PLAYING va GAMEOVER se them sau */
    }

    void draw(){
        SDL_SetRenderDrawColor(ren,0,0,0,255);
        SDL_RenderClear(ren);

        if(state==GameState::MENU)  menu->draw();
        if(state==GameState::GUIDE) guide->draw();

        /* Placeholder cho PLAYING */
        if(state==GameState::PLAYING){
            fillRect(ren,0,0,W,H,Color(100,180,255));
            float sc=H*0.04f;
            std::string msg="GAME COMING SOON";
            drawText(ren,msg,(W-textWidth(msg,sc))/2,(H-7*sc)/2,sc,Color(255,255,0));
            std::string msg2="PRESS ESC TO MENU";
            float sc2=H*0.025f;
            drawText(ren,msg2,(W-textWidth(msg2,sc2))/2,H*0.6f,sc2,Color(255,255,255));
        }

        SDL_RenderPresent(ren);
    }

    void handleKeys(){
        const bool* keys = SDL_GetKeyboardState(nullptr);
        if(keys[SDL_SCANCODE_ESCAPE] && state==GameState::PLAYING)
            state=GameState::MENU;
    }

    void run(){
        while(running){
            handleEvents();
            handleKeys();
            update();
            draw();
        }
    }

    ~Game(){
        delete menu;
        delete guide;
        if(ren) SDL_DestroyRenderer(ren);
        if(win) SDL_DestroyWindow(win);
        SDL_Quit();
    }
};

/* ============================================================
 *  Main
 * ============================================================ */
int main(int argc, char* argv[]){
    Game game(900, 600);
    if(!game.init()) return 1;
    game.run();
    return 0;
}
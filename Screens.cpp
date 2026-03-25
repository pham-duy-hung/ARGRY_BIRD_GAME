#include "Screens.h"

// ================= Lớp MenuScreen =================
MenuScreen::MenuScreen(SDL_Renderer* r, int w, int h)
    : ren(r), W(w), H(h),
      btnPlay (0,0,0,0,"PLAY",  Color(60,180,60), Color(80,220,80), Color(255,255,255),Color(20,120,20)),
      btnGuide(0,0,0,0,"GUIDE", Color(60,120,200),Color(80,160,240),Color(255,255,255),Color(20,60,160)),
      btnQuit (0,0,0,0,"QUIT",  Color(200,60,60), Color(240,80,80), Color(255,255,255),Color(140,20,20))
{
    repositionButtons();

    // Mây
    clouds.push_back(Cloud(100, H*0.12f, 30, 40));
    clouds.push_back(Cloud(400, H*0.08f, 20, 55));
    clouds.push_back(Cloud(650, H*0.15f, 25, 35));
    clouds.push_back(Cloud(900, H*0.10f, 18, 45));

    // Chim (bay trước)
    birds.push_back(Bird(-50,  H*0.25f, 60));
    birds.push_back(Bird(-200, H*0.35f, 45));

    // Heo (bay sau mỗi con chim, offset = khoảng cách theo sau)
    pigs.push_back(PigDeco(-50  - 60.0f, H*0.25f, 60, 60.0f));  // theo sau bird[0]
    pigs.push_back(PigDeco(-200 - 60.0f, H*0.35f, 45, 60.0f));  // theo sau bird[1]
}

void MenuScreen::repositionButtons(){
    float bw = W * 0.28f, bh = H * 0.10f;
    float bx = (W - bw) / 2, by1 = H * 0.55f, gap = H * 0.13f;
    btnPlay .reposition(bx, by1,       bw, bh);
    btnGuide.reposition(bx, by1+gap,   bw, bh);
    btnQuit .reposition(bx, by1+gap*2, bw, bh);
}

void MenuScreen::resize(int w, int h){
    W=w; H=h;
    repositionButtons();
    for(auto& c:clouds) c.y = c.y/H * h;
}

void MenuScreen::handleEvent(const SDL_Event& e){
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

void MenuScreen::update(float dt){
    time += dt;
    titleBounce = sinf(time*2) * 6;
    for(auto& c:clouds) c.update(dt, W);
    for(auto& b:birds)  b.update(dt, W);
    for(auto& p:pigs)   p.update(dt, W);
}

void MenuScreen::drawBackground(){
    for(int i=0;i<H;i++){
        float t = (float)i/H;
        setColor(ren, Color((Uint8)(100+t*60),(Uint8)(160+t*40),(Uint8)(240-t*60)));
        SDL_RenderLine(ren, 0,i,W,i);
    }
    fillRect(ren,0,H*0.88f,W,H*0.12f, Color(80,160,40));
    fillRect(ren,0,H*0.91f,W,H*0.09f, Color(110,70,30));
    for(int gx=0;gx<W;gx+=30){
        float gh = 8 + sinf(gx*0.3f+time)*4;
        setColor(ren,Color(60,140,30));
        SDL_RenderLine(ren,gx,H*0.88f,gx+5,H*0.88f-gh);
        SDL_RenderLine(ren,gx+15,H*0.88f,gx+10,H*0.88f-gh*0.8f);
    }
}

void MenuScreen::drawTitle(){
    float tw = W*0.5f, th = H*0.11f;
    float tx = (W-tw)/2, ty = H*0.08f + titleBounce;

    fillRect(ren,tx+6,ty+6,tw,th,Color(0,0,0,80));
    fillRect(ren,tx,ty,tw,th,Color(220,80,20));
    drawRect(ren,tx,ty,tw,th,Color(255,200,0),4);
    fillRect(ren,tx+4,ty+4,tw-8,th*0.35f,Color(255,255,255,50));

    float sc1 = H*0.01f;
    std::string lbl1 = "ANGRY";
    drawText(ren,lbl1,(W-textWidth(lbl1,sc1))/2 - W*0.12f, ty+th*0.1f, sc1, Color(255,240,0));

    float sc2 = H*0.01f;
    std::string lbl2 = "BIRDS";
    drawText(ren,lbl2,(W-textWidth(lbl2,sc2))/2 + W*0.12f, ty+th*0.1f, sc2, Color(255,255,255));
}

void MenuScreen::drawHighScore(){
    float sc = H*0.01f;
    std::string label = "TOTAL STARS: " + std::to_string(highScore);
    float bx = (W-textWidth(label,sc))/2 - 20, by = H*0.34f;
    float bw2 = textWidth(label,sc) + 40, bh2 = sc*7 + 20;

    fillRect(ren,bx+3,by+3,bw2,bh2,Color(0,0,0,60));
    fillRect(ren,bx,by,bw2,bh2,Color(0,0,0,100));
    drawRect(ren,bx,by,bw2,bh2,Color(255,200,0),2);
    drawText(ren,label,bx+20,by+8,sc,Color(255,220,100));
}

void MenuScreen::drawVersion(){
    float sc = H*0.003f;
    drawText(ren,"V 1.0",W*0.1f,H*0.97f,sc,Color(255,255,255,120));
    std::string res = std::to_string(W)+"X"+std::to_string(H);
    drawText(ren,res,W-textWidth(res,sc)-W*0.1f,H*0.97f,sc,Color(255,255,255,120));
}

void MenuScreen::draw(){
    drawBackground();
    for(auto& c:clouds) c.draw(ren);

    // Vẽ heo trước (ở sau), rồi vẽ chim lên trên
    for(auto& p:pigs)  p.draw(ren, time);
    for(auto& b:birds) b.draw(ren, time);

    drawTitle();
    drawHighScore();
    btnPlay.draw(ren);
    btnGuide.draw(ren);
    btnQuit.draw(ren);
    drawVersion();
}

void MenuScreen::setHighScore(int s){ highScore=s; }

// ================= Lớp GuideScreen =================
GuideScreen::GuideScreen(SDL_Renderer* r, int w, int h)
    : ren(r), W(w), H(h),
      btnBack(0,0,0,0,"BACK", Color(200,120,40),Color(240,160,60),Color(255,255,255),Color(140,60,10))
{ reposition(); }

void GuideScreen::reposition(){
    btnBack.reposition(W*0.38f, H*0.86f, W*0.24f, H*0.09f);
}

void GuideScreen::resize(int w, int h){ W=w; H=h; reposition(); }

void GuideScreen::handleEvent(const SDL_Event& e){
    if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN){
        if(btnBack.clicked(e.button.x,e.button.y)) goBack=true;
    }
    if(e.type==SDL_EVENT_MOUSE_MOTION)
        btnBack.update(e.motion.x,e.motion.y);
}

void GuideScreen::draw(){
    fillRect(ren,0,0,W,H,Color(20,30,60));
    float pw=W*0.8f, ph=H*0.78f, px=(W-pw)/2, py=H*0.05f;
    fillRect(ren,px+5,py+5,pw,ph,Color(0,0,0,80));
    fillRect(ren,px,py,pw,ph,Color(30,50,100));
    drawRect(ren,px,py,pw,ph,Color(255,200,0),3);

    float sc=H*0.015f;
    std::string title="HOW TO PLAY";
    drawText(ren,title,(W-textWidth(title,sc))/2,py+H*0.03f,sc,Color(255,220,0));

    float lsc=H*0.005f, lx=px+pw*0.07f, ly=py+H*0.13f, gap=H*0.078f;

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
        fillCircle(ren, lx-lsc, ly+i*gap+lsc*3.5f, lsc*0.6f, Color(255,200,0));
        drawText(ren, lines[i].txt, lx, ly+i*gap, lsc, lines[i].col);
    }
    btnBack.draw(ren);
}
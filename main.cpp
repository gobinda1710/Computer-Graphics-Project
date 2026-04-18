
/*
 * =============================================================
 *   BANGLA HAT BAZAR - 2D Computer Graphics Mini Project
 * =============================================================
 *   [1] DDA Line Algorithm
 *   [2] Bresenham Line Algorithm
 *   [3] Midpoint Circle Algorithm
 *   [4] Transformations: Translation, Rotation, Scaling,
 *                        Reflection-Y, Shear-X
 *   [5] Moving Objects: Rickshaw, Bullock Cart, Clouds, Birds
 *   [6] Real-world theme: Bangla rural Hat Bazar
 * =============================================================
 *  Compile Linux  : g++ bangla_hat_bazar.cpp -o hat -lGL -lGLU -lglut -lm
 *  Compile Windows: g++ bangla_hat_bazar.cpp -o hat.exe -lopengl32 -lglu32 -lfreeglut
 *  Controls: SPACE=Pause  UP/DOWN=Speed  ESC=Quit
 * =============================================================
 */

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <cstdio>

const int WIN_W = 1280;
const int WIN_H = 680;

// ─── Global State ─────────────────────────────────────────────────
float gTime     = 0.f;
float gSpeed    = 1.f;
bool  gPaused   = false;

float rickshawX = -220.f;
float bullockX  = -500.f;
float cloudX[3] = {60.f, 460.f, 840.f};
float birdX[5]  = {80.f,290.f,530.f,760.f,1020.f};
float birdY[5]  = {570.f,590.f,578.f,562.f,584.f};
float sunAngle  = 0.f;
float wheelAngle= 0.f;
float rickLeg   = 0.f;
float flagWave  = 0.f;   // decorative flag wave

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 1: DDA Line
// ══════════════════════════════════════════════════════════════════
void ddaLine(float x1,float y1,float x2,float y2){
    float dx=x2-x1, dy=y2-y1;
    float steps=(fabsf(dx)>=fabsf(dy))?fabsf(dx):fabsf(dy);
    if(steps==0){glBegin(GL_POINTS);glVertex2f(x1,y1);glEnd();return;}
    float xi=dx/steps, yi=dy/steps, x=x1, y=y1;
    glBegin(GL_POINTS);
    for(int i=0;i<=(int)steps;i++){glVertex2f(roundf(x),roundf(y));x+=xi;y+=yi;}
    glEnd();
}

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 2: Bresenham Line
// ══════════════════════════════════════════════════════════════════
void bresenhamLine(int x1,int y1,int x2,int y2){
    int dx=abs(x2-x1),dy=abs(y2-y1);
    int sx=(x1<x2)?1:-1, sy=(y1<y2)?1:-1, err=dx-dy;
    glBegin(GL_POINTS);
    while(true){
        glVertex2f((float)x1,(float)y1);
        if(x1==x2&&y1==y2)break;
        int e2=2*err;
        if(e2>-dy){err-=dy;x1+=sx;}
        if(e2< dx){err+=dx;y1+=sy;}
    }
    glEnd();
}

// ══════════════════════════════════════════════════════════════════
//  ALGORITHM 3: Midpoint Circle
// ══════════════════════════════════════════════════════════════════
void midpointCircle(int cx,int cy,int r){
    int x=0,y=r,p=1-r;
    glBegin(GL_POINTS);
    while(x<=y){
        glVertex2f(cx+x,cy+y);glVertex2f(cx-x,cy+y);
        glVertex2f(cx+x,cy-y);glVertex2f(cx-x,cy-y);
        glVertex2f(cx+y,cy+x);glVertex2f(cx-y,cy+x);
        glVertex2f(cx+y,cy-x);glVertex2f(cx-y,cy-x);
        x++; if(p<0)p+=2*x+1; else{y--;p+=2*(x-y)+1;}
    }
    glEnd();
}

// ─── 2D Transformation Matrices ───────────────────────────────────
void applyTranslation(float tx,float ty){float m[]={1,0,0,0,0,1,0,0,0,0,1,0,tx,ty,0,1};glMultMatrixf(m);}
void applyRotation(float d){float r=d*(float)M_PI/180,c=cosf(r),s=sinf(r);float m[]={c,s,0,0,-s,c,0,0,0,0,1,0,0,0,0,1};glMultMatrixf(m);}
void applyScale(float sx,float sy){float m[]={sx,0,0,0,0,sy,0,0,0,0,1,0,0,0,0,1};glMultMatrixf(m);}
void applyReflectionY(){float m[]={-1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};glMultMatrixf(m);}
void applyShearX(float sh){float m[]={1,0,0,0,sh,1,0,0,0,0,1,0,0,0,0,1};glMultMatrixf(m);}

// ─── GL Helpers ───────────────────────────────────────────────────
void setColor(float r,float g,float b){glColor3f(r,g,b);}
void fillRect(float x,float y,float w,float h){
    glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
void fillCircle(float cx,float cy,float r,int s=48){
    glBegin(GL_POLYGON);for(int i=0;i<s;i++){float a=2*M_PI*i/s;glVertex2f(cx+r*cosf(a),cy+r*sinf(a));}glEnd();}
void fillEllipse(float cx,float cy,float rx,float ry,int s=36){
    glBegin(GL_POLYGON);for(int i=0;i<s;i++){float a=2*M_PI*i/s;glVertex2f(cx+rx*cosf(a),cy+ry*sinf(a));}glEnd();}
void fillTri(float x1,float y1,float x2,float y2,float x3,float y3){
    glBegin(GL_TRIANGLES);glVertex2f(x1,y1);glVertex2f(x2,y2);glVertex2f(x3,y3);glEnd();}
void thickLine(float x1,float y1,float x2,float y2,float w){
    glLineWidth(w);glBegin(GL_LINES);glVertex2f(x1,y1);glVertex2f(x2,y2);glEnd();glLineWidth(1);}
void drawText(float x,float y,const char*s,void*f=GLUT_BITMAP_HELVETICA_12){
    glRasterPos2f(x,y);for(const char*c=s;*c;c++)glutBitmapCharacter(f,*c);}

// ══════════════════════════════════════════════════════════════════
//  WHEEL — Midpoint Circle + Bresenham spokes
// ══════════════════════════════════════════════════════════════════
void drawWheel(float cx,float cy,float r,float angle,bool large=false){
    setColor(0.13f,0.13f,0.13f); fillCircle(cx,cy,r);
    setColor(0.40f,0.40f,0.44f); fillCircle(cx,cy,r-4.f);
    int n=large?10:8;
    setColor(0.85f,0.85f,0.85f);
    glPointSize(1.8f);
    for(int i=0;i<n;i++){
        float a=angle+i*(float)M_PI/n;
        bresenhamLine((int)cx,(int)cy,(int)(cx+(r-5)*cosf(a)),(int)(cy+(r-5)*sinf(a)));
    }
    glPointSize(1.f);
    setColor(0.56f,0.56f,0.60f); fillCircle(cx,cy,4.5f);
    setColor(0.23f,0.23f,0.26f); midpointCircle((int)cx,(int)cy,4);
    setColor(0.05f,0.05f,0.05f);
    glPointSize(2.f);
    midpointCircle((int)cx,(int)cy,(int)r);
    midpointCircle((int)cx,(int)cy,(int)(r-1));
    glPointSize(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  SUN
// ══════════════════════════════════════════════════════════════════
void drawSun(float cx,float cy,float r){
    setColor(1.f,0.93f,0.26f);
    glPointSize(2.f);
    for(int i=0;i<12;i++){
        float a=sunAngle+i*(float)M_PI/6.f;
        ddaLine(cx+(r+4)*cosf(a),cy+(r+4)*sinf(a),cx+(r+25)*cosf(a),cy+(r+25)*sinf(a));
    }
    glPointSize(1.f);
    setColor(1.f,0.88f,0.10f); fillCircle(cx,cy,r);
    setColor(0.95f,0.74f,0.06f);
    glPointSize(2.f);
    midpointCircle((int)cx,(int)cy,(int)r);
    midpointCircle((int)cx,(int)cy,(int)(r-2));
    glPointSize(1.f);
    // face
    setColor(0.80f,0.60f,0.05f);
    fillCircle(cx-8,cy+5,3); fillCircle(cx+8,cy+5,3);
    glBegin(GL_LINE_STRIP);
    setColor(0.80f,0.60f,0.05f);
    for(int i=0;i<8;i++){float a=-0.5f+i*0.15f;glVertex2f(cx-5+i*2,cy-4+3*sinf(a+1.5f));}
    glEnd();
}

// ══════════════════════════════════════════════════════════════════
//  CLOUD
// ══════════════════════════════════════════════════════════════════
void drawCloud(float cx,float cy){
    setColor(0.97f,0.97f,0.97f);
    fillCircle(cx,cy,27);    fillCircle(cx+32,cy+11,36);
    fillCircle(cx+70,cy+8,27); fillCircle(cx+94,cy+3,22);
    fillCircle(cx+24,cy-10,20); fillCircle(cx+60,cy-14,24);
    // shadow
    setColor(0.88f,0.88f,0.90f);
    fillEllipse(cx+47,cy-12,55,7);
}

// ══════════════════════════════════════════════════════════════════
//  BIRD
// ══════════════════════════════════════════════════════════════════
void drawBird(float x,float y,float t){
    setColor(0.12f,0.08f,0.06f);
    float wy=sinf(t)*8.f;
    glLineWidth(2.f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(x-15,y+wy);glVertex2f(x,y);glVertex2f(x+15,y+wy);
    glEnd();
    glLineWidth(1.f);
}

// ══════════════════════════════════════════════════════════════════
//  SKY & GROUND
// ══════════════════════════════════════════════════════════════════
void drawSky(){
    glBegin(GL_QUADS);
    glColor3f(0.24f,0.55f,0.90f);glVertex2f(0,WIN_H);glVertex2f(WIN_W,WIN_H);
    glColor3f(0.55f,0.82f,1.00f);glVertex2f(WIN_W,355);glVertex2f(0,355);
    glEnd();
}

void drawGround(){
    // far fields
    setColor(0.34f,0.63f,0.18f); fillRect(0,370,WIN_W,52);
    setColor(0.28f,0.57f,0.14f); fillRect(0,422,WIN_W,60);
    // grass strip
    setColor(0.32f,0.60f,0.18f); fillRect(0,345,WIN_W,28);
    // dirt road
    setColor(0.72f,0.56f,0.33f); fillRect(0,128,WIN_W,220);
    // Road ruts (DDA)
    setColor(0.61f,0.47f,0.26f);
    glPointSize(1.5f);
    ddaLine(0,200,WIN_W,206); ddaLine(0,174,WIN_W,178);
    glPointSize(1.f);
    // dust patches
    setColor(0.65f,0.50f,0.28f);
    for(int i=0;i<8;i++) fillEllipse(70+i*155.f,218,38,7);
}

void drawTree(float x,float y,float s){
    setColor(0.38f,0.22f,0.07f); fillRect(x-5*s,y,10*s,52*s);
    setColor(0.13f,0.47f,0.10f); fillTri(x-36*s,y+52*s,x+36*s,y+52*s,x,y+120*s);
    setColor(0.17f,0.53f,0.13f); fillTri(x-29*s,y+85*s,x+29*s,y+85*s,x,y+150*s);
    setColor(0.21f,0.59f,0.16f); fillTri(x-21*s,y+115*s,x+21*s,y+115*s,x,y+174*s);
}

// ══════════════════════════════════════════════════════════════════
//  STALL BUILDER
// ══════════════════════════════════════════════════════════════════
void buildStall(float x,float y,float w,float h,
                float rR,float rG,float rB,
                float wR,float wG,float wB,
                const char* sign,float sR,float sG,float sB){
    // Wall
    setColor(wR,wG,wB); fillRect(x,y,w,h);
    // Plank texture lines
    setColor(wR*0.88f,wG*0.88f,wB*0.88f);
    for(int i=1;i<4;i++) fillRect(x,y+i*(h/4),w,2);
    // Roof trapezoid
    setColor(rR,rG,rB);
    glBegin(GL_QUADS);
    glVertex2f(x-14,y+h);     glVertex2f(x+w+14,y+h);
    glVertex2f(x+w+24,y+h+34);glVertex2f(x-24,y+h+34);
    glEnd();
    // Roof edge
    setColor(rR*0.70f,rG*0.70f,rB*0.70f);
    fillRect(x-24,y+h+30,w+48,6);
    // Wooden posts (Bresenham)
    setColor(0.34f,0.18f,0.05f);
    glPointSize(5.f);
    bresenhamLine((int)(x+5),(int)y,(int)(x+5),(int)(y+h));
    bresenhamLine((int)(x+w-6),(int)y,(int)(x+w-6),(int)(y+h));
    glPointSize(1.f);
    // Sign banner
    setColor(sR,sG,sB); fillRect(x+4,y+h-2,w-8,20);
    setColor(1,1,1);
    glPointSize(1.f);
    bresenhamLine((int)(x+4),(int)(y+h-2),(int)(x+w-4),(int)(y+h-2));
    bresenhamLine((int)(x+4),(int)(y+h+18),(int)(x+w-4),(int)(y+h+18));
    setColor(1,1,1);
    drawText(x+8,y+h+5,sign,GLUT_BITMAP_HELVETICA_10);
}

// ══════════════════════════════════════════════════════════════════
//  STALL CONTENTS
// ══════════════════════════════════════════════════════════════════
void drawVegetables(float x,float y){
    // Basket
    setColor(0.56f,0.36f,0.12f);
    glBegin(GL_QUADS);
    glVertex2f(x,y-9);glVertex2f(x+78,y-9);glVertex2f(x+73,y+2);glVertex2f(x+5,y+2);
    glEnd();
    // Tomatoes
    setColor(0.88f,0.16f,0.08f);
    for(int i=0;i<5;i++) fillCircle(x+8+i*14,y+9,5);
    // Greens
    setColor(0.12f,0.65f,0.16f);
    for(int i=0;i<4;i++) fillEllipse(x+4+i*16,y+22,8,4);
    // Pumpkin
    setColor(0.90f,0.50f,0.06f); fillEllipse(x+60,y+12,12,9);
    setColor(0.24f,0.52f,0.08f); fillRect(x+63,y+20,3,8);
    // Brinjal (purple)
    setColor(0.50f,0.10f,0.55f); fillEllipse(x+20,y+12,6,9);
    setColor(0.24f,0.52f,0.08f); fillRect(x+22,y+20,3,5);
    // Cauliflower
    setColor(0.95f,0.94f,0.86f); fillCircle(x+40,y+12,7);
    setColor(0.24f,0.52f,0.08f); fillRect(x+37,y+5,6,5);
}

void drawFruits(float x,float y){
    // Mango pile
    setColor(0.58f,0.36f,0.12f);
    glBegin(GL_QUADS);
    glVertex2f(x,y-8);glVertex2f(x+80,y-8);glVertex2f(x+75,y+2);glVertex2f(x+5,y+2);
    glEnd();
    setColor(0.95f,0.72f,0.05f);
    for(int i=0;i<4;i++) fillEllipse(x+10+i*18,y+10,8,10);
    // Banana bunch
    setColor(0.95f,0.90f,0.10f);
    for(int i=0;i<5;i++){
        float a=i*0.3f;
        glBegin(GL_POLYGON);
        glVertex2f(x+62+8*cosf(a),y+8+12*sinf(a));
        glVertex2f(x+68+8*cosf(a+0.4f),y+10+12*sinf(a+0.4f));
        glVertex2f(x+66,y+22);
        glEnd();
    }
    // Guava
    setColor(0.50f,0.82f,0.30f);
    fillCircle(x+32,y+14,6); fillCircle(x+48,y+12,7);
}

void drawSpicesGrain(float x,float y){
    // Sacks
    for(int i=0;i<3;i++){
        setColor(0.70f,0.60f,0.38f);
        fillEllipse(x+20+i*38,y+14,16,20);
        setColor(0.50f,0.37f,0.16f); fillRect(x+12+i*38,y+27,10,5);
    }
    // Spice pots
    float sc[3][3]={{0.88f,0.30f,0.08f},{0.95f,0.82f,0.10f},{0.68f,0.18f,0.08f}};
    for(int i=0;i<3;i++){
        setColor(0.55f,0.38f,0.18f);
        fillRect(x+i*26,y-4,22,10);
        setColor(sc[i][0],sc[i][1],sc[i][2]);
        fillEllipse(x+11+i*26,y+4,9,5);
    }
}

void drawFish(float x,float y){
    setColor(0.82f,0.91f,1.f); fillEllipse(x+46,y-2,47,10);
    setColor(0.54f,0.72f,0.86f);
    for(int i=0;i<3;i++){
        float fx=x+i*28,fy=y+5;
        fillEllipse(fx+14,fy,14,5.5f);
        fillTri(fx,fy-5,fx,fy+5,fx-10,fy);
        setColor(0.06f,0.06f,0.06f); fillCircle(fx+22,fy+1,2);
        setColor(0.54f,0.72f,0.86f);
    }
    // Hilsa fish (bigger, silver)
    setColor(0.76f,0.82f,0.90f);
    fillEllipse(x+55,y-12,22,8);
    fillTri(x+33,y-16,x+33,y-8,x+22,y-12);
    setColor(0.06f,0.06f,0.06f); fillCircle(x+72,y-12,2.5f);
    // Ice sheen
    setColor(0.90f,0.96f,1.f);
    fillEllipse(x+46,y-6,44,5);
}

void drawPots(float x,float y){
    for(int i=0;i<3;i++){
        float px=x+i*36;
        setColor(0.66f,0.32f,0.12f);
        fillEllipse(px+12,y+6,10,5);
        fillRect(px+3,y-18,18,25);
        fillEllipse(px+12,y-18,10,5);
        setColor(0.76f,0.42f,0.18f); fillEllipse(px+12,y+2,8,3);
        // Pattern ring (midpoint circle)
        setColor(0.50f,0.24f,0.06f);
        glPointSize(1.f);
        midpointCircle((int)(px+12),(int)(y-18),9);
        midpointCircle((int)(px+12),(int)(y-10),7);
    }
    // Large decorative pot
    setColor(0.60f,0.28f,0.10f);
    fillEllipse(x+114,y,18,24);
    fillEllipse(x+114,y+20,14,6);
    setColor(0.80f,0.52f,0.24f);
    fillEllipse(x+114,y+10,12,4);
    midpointCircle((int)(x+114),(int)(y),17);
}

void drawCloths(float x,float y,float h){
    float c[6][3]={{0.90f,0.16f,0.16f},{0.16f,0.36f,0.90f},
                   {0.90f,0.78f,0.08f},{0.70f,0.16f,0.70f},
                   {0.10f,0.70f,0.50f},{0.90f,0.50f,0.10f}};
    for(int i=0;i<6;i++){
        setColor(c[i][0],c[i][1],c[i][2]);
        glBegin(GL_QUADS);
        glVertex2f(x+i*22,y+h);glVertex2f(x+i*22+20,y+h);
        glVertex2f(x+i*22+18,y);glVertex2f(x+i*22+2,y);
        glEnd();
        setColor(c[i][0]*0.65f,c[i][1]*0.65f,c[i][2]*0.65f);
        fillRect(x+i*22+3,y+h*0.35f,14,3);
        fillRect(x+i*22+3,y+h*0.65f,14,3);
    }
}

void drawSweets(float x,float y){
    // Display tray
    setColor(0.70f,0.50f,0.20f); fillRect(x,y,90,8);
    // Rasgulla (white balls)
    setColor(0.96f,0.94f,0.88f);
    for(int i=0;i<4;i++) fillCircle(x+10+i*20,y+17,8);
    // Jalebi (orange spirals – approximate)
    setColor(0.95f,0.56f,0.10f);
    for(int i=0;i<3;i++){
        float jx=x+5+i*28,jy=y+35;
        for(int j=0;j<16;j++){
            float a=j*0.4f, r=4+j*0.5f;
            fillCircle(jx+r*cosf(a),jy+r*sinf(a)*0.5f,2.5f);
        }
    }
    // Mishti doi pot
    setColor(0.68f,0.34f,0.12f); fillEllipse(x+75,y+20,10,12);
    setColor(0.82f,0.62f,0.28f); fillEllipse(x+75,y+28,8,4);
}

void drawHardware(float x,float y){
    // Rope coils
    setColor(0.70f,0.60f,0.35f);
    for(int i=0;i<3;i++) midpointCircle((int)(x+14+i*30),(int)(y+14),12);
    fillCircle(x+14,y+14,10); fillCircle(x+44,y+14,10); fillCircle(x+74,y+14,10);
    setColor(0.60f,0.50f,0.25f);
    midpointCircle((int)(x+14),(int)(y+14),8);
    midpointCircle((int)(x+44),(int)(y+14),8);
    midpointCircle((int)(x+74),(int)(y+14),8);
    // Hanging tools
    setColor(0.60f,0.60f,0.65f);
    for(int i=0;i<4;i++){
        float tx=x+8+i*22;
        fillRect(tx,y+28,6,20);    // handle
        fillEllipse(tx+3,y+48,8,4); // head
    }
}

// Shopkeeper (sitting cross-legged)
void shopkeeper(float x,float y,float r,float g,float b){
    setColor(r*0.75f,g*0.75f,b*0.75f); fillEllipse(x,y+8,18,8);
    setColor(r,g,b); fillRect(x-8,y+14,16,24);
    setColor(0.70f,0.50f,0.35f); fillCircle(x,y+40,9);
    setColor(0.06f,0.02f,0.01f); fillEllipse(x,y+44,9,4);
    // Prayer cap or topi
    setColor(0.88f,0.84f,0.70f);
    fillEllipse(x,y+47,9,4); fillRect(x-9,y+46,18,4);
}

// ══════════════════════════════════════════════════════════════════
//  FULL MARKET SCENE (stalls fill the whole road)
// ══════════════════════════════════════════════════════════════════
void drawMarket(){
    // ── LEFT BLOCK ──────────────────────────────────────────
    // Stall 1: Taja Sobzi
    buildStall(5,258,152,84,0.13f,0.56f,0.13f,0.82f,0.72f,0.52f,
               "Taja Sobzi",0.09f,0.48f,0.09f);
    drawVegetables(13,274);
    shopkeeper(72,260,0.88f,0.82f,0.70f);

    // Stall 2: Allah Bharosa (cloth)
    buildStall(170,262,135,80,0.83f,0.33f,0.07f,0.80f,0.70f,0.50f,
               "Allah Bharosa",0.76f,0.26f,0.05f);
    drawCloths(178,264,72);
    shopkeeper(238,265,0.85f,0.80f,0.68f);

    // Stall 3: Mudir Dokan (grocery)
    buildStall(5,162,130,90,0.13f,0.30f,0.73f,0.78f,0.68f,0.48f,
               "Mudir Dokan",0.08f,0.23f,0.66f);
    drawSpicesGrain(8,175);
    shopkeeper(68,164,0.86f,0.80f,0.68f);

    // ── CENTRE-LEFT BLOCK ───────────────────────────────────
    // Stall 4: Misti Ghor (sweets) — fills empty left-centre
    buildStall(320,258,145,84,0.88f,0.55f,0.10f,0.82f,0.72f,0.52f,
               "Misti Ghor",0.82f,0.45f,0.06f);
    drawSweets(328,268);
    shopkeeper(388,260,0.84f,0.78f,0.66f);

    // Stall 5: Fol Bazar (fruits) — upper row centre-left
    buildStall(320,162,145,90,0.90f,0.20f,0.20f,0.80f,0.70f,0.50f,
               "Fol Bazar",0.84f,0.14f,0.14f);
    drawFruits(328,174);
    shopkeeper(388,164,0.88f,0.82f,0.70f);

    // ── CENTRE BLOCK ────────────────────────────────────────
    // Stall 6: Hardware / Dokan (rope, tools)
    buildStall(640,258,145,84,0.48f,0.28f,0.08f,0.80f,0.70f,0.50f,
               "Lohar Dokan",0.42f,0.22f,0.05f);
    drawHardware(648,272);
    shopkeeper(708,260,0.85f,0.79f,0.67f);

    // Stall 7: Sharee upper centre
    buildStall(640,162,145,90,0.70f,0.14f,0.60f,0.80f,0.70f,0.50f,
               "Sharee Ghor",0.64f,0.08f,0.54f);
    drawCloths(648,164,78);
    shopkeeper(708,164,0.86f,0.80f,0.68f);

    // ── RIGHT-CENTRE BLOCK ──────────────────────────────────
    // Stall 8: Fish
    buildStall(850,258,152,84,0.09f,0.48f,0.70f,0.80f,0.70f,0.50f,
               "Macher Bazar",0.07f,0.40f,0.63f);
    drawFish(858,284);
    shopkeeper(918,260,0.86f,0.80f,0.68f);

    // Stall 9: Pottery upper
    buildStall(850,162,130,90,0.70f,0.34f,0.09f,0.78f,0.68f,0.48f,
               "Matir Poth",0.62f,0.26f,0.05f);
    drawPots(858,192);
    shopkeeper(912,164,0.85f,0.79f,0.67f);

    // ── RIGHT BLOCK ─────────────────────────────────────────
    // Stall 10: Cloth right
    buildStall(1060,262,148,80,0.78f,0.13f,0.20f,0.80f,0.70f,0.50f,
               "Kapor Ghor",0.70f,0.08f,0.14f);
    drawCloths(1068,264,72);
    shopkeeper(1128,265,0.84f,0.78f,0.66f);

    // Stall 11: Grocery right upper
    buildStall(1060,162,148,90,0.28f,0.62f,0.28f,0.78f,0.68f,0.48f,
               "Ata Dal Ghor",0.22f,0.56f,0.22f);
    drawSpicesGrain(1065,175);
    shopkeeper(1128,164,0.86f,0.80f,0.68f);

    // ── FAR RIGHT ───────────────────────────────────────────
    // Stall 12: small stall end
    buildStall(1222,258,52,84,0.60f,0.20f,0.08f,0.78f,0.68f,0.48f,
               "Pan",0.54f,0.14f,0.05f);
    setColor(0.16f,0.56f,0.16f);
    for(int i=0;i<4;i++) fillEllipse(1228+i*10,276,6,8);
    shopkeeper(1247,260,0.84f,0.78f,0.66f);
}

// ══════════════════════════════════════════════════════════════════
//  PEOPLE
// ══════════════════════════════════════════════════════════════════
void drawPerson(float x,float y,float r,float g,float b,
                float sR,float sG,float sB,float ls,bool load=false){
    float la=sinf(ls)*15.f;
    setColor(0.24f,0.24f,0.50f);
    // Legs (polygon)
    glBegin(GL_QUADS);
    glVertex2f(x-7,y);glVertex2f(x-1,y);
    glVertex2f(x-1+la*0.2f,y+28);glVertex2f(x-7+la*0.1f,y+28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(x+1,y);glVertex2f(x+7,y);
    glVertex2f(x+7-la*0.2f,y+28);glVertex2f(x+1-la*0.1f,y+28);
    glEnd();
    // Shirt
    setColor(r,g,b); fillRect(x-9,y+26,18,28);
    // Arms
    setColor(sR,sG,sB);
    thickLine(x-8,y+47,x-18,y+37,3);
    thickLine(x+8,y+47,x+18,y+37,3);
    // Load on head
    if(load){
        setColor(0.65f,0.55f,0.35f);
        fillEllipse(x,y+60,14,9);
        fillRect(x-12,y+52,24,10);
    }
    // Head
    setColor(sR,sG,sB); fillCircle(x,y+57,10);
    setColor(0.06f,0.02f,0.01f); fillEllipse(x,y+61,10,4);
    // Lungi pattern
    setColor(r*0.78f,g*0.78f,b*0.78f);
    fillRect(x-8,y+4,4,22); fillRect(x+4,y+4,4,22);
}

void drawWoman(float x,float y,float r,float g,float b,float ls){
    float la=sinf(ls)*11.f;
    // Saree lower
    setColor(r*0.78f,g*0.78f,b*0.78f);
    glBegin(GL_QUADS);
    glVertex2f(x-10,y);glVertex2f(x+10,y);
    glVertex2f(x+9+la*0.1f,y+28);glVertex2f(x-9+la*0.1f,y+28);
    glEnd();
    // Blouse
    setColor(r,g,b); fillRect(x-9,y+26,18,26);
    // Saree drape
    float bv=b*1.08f; if(bv>1.f)bv=1.f;
    setColor(r,g,bv);
    glBegin(GL_QUADS);
    glVertex2f(x-13,y+26);glVertex2f(x+13,y+26);
    glVertex2f(x+20,y+48);glVertex2f(x-16,y+48);
    glEnd();
    // Arm
    setColor(0.72f,0.52f,0.36f); thickLine(x-8,y+46,x-17,y+36,3);
    // Head
    setColor(0.72f,0.52f,0.36f); fillCircle(x,y+54,9);
    // Bun + bindi
    setColor(0.06f,0.02f,0.01f); fillEllipse(x,y+58,9,4); fillCircle(x,y+64,5);
    setColor(0.85f,0.06f,0.06f); fillCircle(x,y+57,1.5f);
    // Bangles
    setColor(0.90f,0.70f,0.10f);
    midpointCircle((int)(x-17),(int)(y+37),4);
}

void drawOldMan(float x,float y,float ls){
    float la=sinf(ls)*10.f;
    setColor(0.55f,0.55f,0.55f); // dhoti
    glBegin(GL_QUADS);
    glVertex2f(x-8,y);glVertex2f(x+8,y);
    glVertex2f(x+7+la*0.1f,y+28);glVertex2f(x-7+la*0.1f,y+28);
    glEnd();
    setColor(0.88f,0.84f,0.78f); fillRect(x-9,y+26,18,26);
    setColor(0.74f,0.54f,0.38f);
    thickLine(x-8,y+46,x-18,y+36,3); thickLine(x+8,y+46,x+18,y+36,3);
    // Walking stick
    setColor(0.50f,0.30f,0.10f);
    thickLine(x+18,y+37,x+22,y-2,2);
    setColor(0.74f,0.54f,0.38f); fillCircle(x,y+54,9);
    setColor(0.84f,0.78f,0.70f); fillEllipse(x,y+60,9,4); // white hair
    setColor(0.80f,0.74f,0.68f); fillCircle(x,y+65,5);
    // Beard
    setColor(0.84f,0.80f,0.76f); fillEllipse(x,y+49,5,4);
}

void drawChild(float x,float y,float r,float g,float b,float ls){
    glPushMatrix();
    applyTranslation(x,y);
    applyScale(0.58f,0.58f);   // [TRANSFORM: SCALING]
    float la=sinf(ls)*20.f;
    setColor(0.26f,0.26f,0.54f);
    glBegin(GL_QUADS);
    glVertex2f(-6,0);glVertex2f(-1,0);glVertex2f(-1+la*0.2f,28);glVertex2f(-6+la*0.1f,28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(1,0);glVertex2f(6,0);glVertex2f(6-la*0.2f,28);glVertex2f(1-la*0.1f,28);
    glEnd();
    setColor(r,g,b); fillRect(-8,26,16,26);
    setColor(0.78f,0.58f,0.42f); fillCircle(0,55,9);
    setColor(0.06f,0.02f,0.01f); fillEllipse(0,59,9,4);
    glPopMatrix();
}

void drawPedestrians(){
    float t=gTime;

    // ─── left cluster ───────────────────────────────────────
    drawWoman(162,160, 0.88f,0.70f,0.06f, t*2.2f);
    drawPerson(198,162, 0.84f,0.78f,0.68f, 0.68f,0.48f,0.34f, t*2.f);
    drawChild(226,175,  0.56f,0.74f,0.88f, t*3.2f);
    drawWoman(255,160, 0.82f,0.16f,0.50f, t*1.7f);
    drawPerson(290,162, 0.30f,0.52f,0.78f, 0.70f,0.50f,0.35f, t*2.3f);

    // Man carrying sack (load on head) — DDA-based leaning
    drawPerson(470,155, 0.86f,0.80f,0.70f, 0.70f,0.50f,0.36f, t*2.5f, true);

    // ─── centre-left cluster ────────────────────────────────
    drawWoman(530,160, 0.92f,0.38f,0.65f, t*1.9f);
    drawPerson(565,162, 0.28f,0.55f,0.25f, 0.70f,0.50f,0.36f, t*2.1f);
    drawOldMan(600,162, t*1.4f);
    drawChild(628,175,  0.90f,0.50f,0.10f, t*2.8f);

    // ─── centre cluster ─────────────────────────────────────
    drawPerson(770,162, 0.85f,0.20f,0.20f, 0.72f,0.52f,0.37f, t*2.0f);
    drawWoman(806,160, 0.20f,0.60f,0.85f, t*1.85f);
    drawChild(836,175,  0.95f,0.78f,0.20f, t*3.0f);
    drawWoman(865,160, 0.65f,0.15f,0.65f, t*2.1f);

    // ─── centre-right cluster ───────────────────────────────
    drawPerson(990,162, 0.88f,0.55f,0.12f, 0.72f,0.52f,0.37f, t*1.95f);
    drawWoman(1025,160, 0.12f,0.58f,0.38f, t*2.0f);
    drawOldMan(1058,162, t*1.3f);

    // ─── far right ──────────────────────────────────────────
    drawPerson(1190,162, 0.30f,0.55f,0.78f, 0.68f,0.48f,0.34f, t*2.2f);
    drawWoman(1224,160, 0.88f,0.26f,0.58f, t*1.8f);
}

// ══════════════════════════════════════════════════════════════════
//  RICKSHAW (moving object — Translation)
// ══════════════════════════════════════════════════════════════════
void drawRickshaw(float x,float y){
    glPushMatrix();
    applyTranslation(x,y);   // [TRANSFORM: TRANSLATION]

    // Hood
    setColor(0.68f,0.08f,0.08f);
    glBegin(GL_QUADS);
    glVertex2f(16,62);glVertex2f(118,62);glVertex2f(128,98);glVertex2f(6,98);
    glEnd();
    // Fringe
    setColor(0.92f,0.82f,0.14f);
    for(int i=0;i<10;i++){
        glBegin(GL_TRIANGLES);
        glVertex2f(6+i*12,62);glVertex2f(14+i*12,62);glVertex2f(10+i*12,53);
        glEnd();
    }
    // Decorative stripe on hood
    setColor(0.92f,0.82f,0.14f);
    fillRect(8,78,110,4);
    // Seat
    setColor(0.38f,0.22f,0.06f); fillRect(10,32,112,32);
    setColor(0.52f,0.32f,0.12f); fillRect(13,62,106,5);

    // Passenger 1 (woman, pink saree)
    setColor(0.88f,0.34f,0.64f); fillRect(30,38,26,28);
    setColor(0.78f,0.58f,0.43f); fillCircle(43,70,10);
    setColor(0.06f,0.02f,0.01f); fillEllipse(43,74,10,4);
    setColor(0.64f,0.12f,0.48f);
    glBegin(GL_QUADS);
    glVertex2f(26,64);glVertex2f(58,64);glVertex2f(56,76);glVertex2f(24,76);
    glEnd();

    // Passenger 2 (child, yellow shirt)
    setColor(0.92f,0.78f,0.10f); fillRect(58,44,18,22);
    setColor(0.78f,0.58f,0.43f); fillCircle(67,68,7);
    setColor(0.06f,0.02f,0.01f); fillEllipse(67,71,7,3);

    // Puller
    setColor(0.84f,0.78f,0.68f); fillRect(106,40,20,26);
    setColor(0.70f,0.50f,0.36f); fillCircle(116,72,9);
    setColor(0.52f,0.15f,0.15f); fillEllipse(116,75,9,3);
    thickLine(116,56,145,50,3);
    // Puller legs
    float ls=sinf(rickLeg)*20.f;
    setColor(0.22f,0.37f,0.60f);
    glBegin(GL_QUADS);
    glVertex2f(106,20);glVertex2f(115,20);
    glVertex2f(115+ls*0.3f,40);glVertex2f(106,40);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(116,20);glVertex2f(125,20);
    glVertex2f(125,40);glVertex2f(116-ls*0.3f,40);
    glEnd();
    // Frame (DDA)
    setColor(0.25f,0.25f,0.25f);
    glPointSize(3.5f);
    ddaLine(6,30,160,30); ddaLine(10,30,10,64);
    ddaLine(124,30,124,64); ddaLine(134,40,160,40);
    ddaLine(160,22,160,50);
    glPointSize(1.f);
    // Wheels
    drawWheel(26,20,22,wheelAngle);
    drawWheel(153,20,22,wheelAngle);

    glPopMatrix();
}

// ══════════════════════════════════════════════════════════════════
//  BULLOCK CART (moving — Translation)
// ══════════════════════════════════════════════════════════════════
void drawBullockCart(float x,float y){
    glPushMatrix();
    applyTranslation(x,y);   // [TRANSFORM: TRANSLATION]

    for(int b=0;b<2;b++){
        float bx=4.f+b*34.f;
        setColor(0.66f,0.57f,0.40f); fillEllipse(bx+32,44,40,18);
        setColor(0.62f,0.53f,0.38f); fillEllipse(bx+70,52,18,12);
        // Horns (DDA)
        setColor(0.82f,0.76f,0.58f);
        glPointSize(2.f);
        ddaLine(bx+73,62,bx+65,77); ddaLine(bx+79,62,bx+87,76);
        glPointSize(1.f);
        // Nose ring (midpoint circle)
        setColor(0.86f,0.16f,0.16f);
        midpointCircle((int)(bx+76),(int)46,3);
        // Eye
        setColor(0.08f,0.05f,0.02f); fillCircle(bx+75,54,2);
        // Legs
        setColor(0.58f,0.49f,0.33f);
        float lo=sinf(wheelAngle*0.7f+b*0.5f)*8.f;
        fillRect(bx+15,22,7,22+lo); fillRect(bx+26,22,7,22-lo);
        fillRect(bx+44,22,7,22-lo); fillRect(bx+55,22,7,22+lo);
        // Hump
        setColor(0.63f,0.54f,0.38f);
        fillEllipse(bx+20,58,12,8);
        // Tail (DDA)
        glPointSize(1.5f);
        ddaLine(bx+1,44,bx-12,36);
        glPointSize(1.f);
    }
    // Yoke
    setColor(0.38f,0.22f,0.06f); fillRect(50,62,70,6);
    // Chain
    setColor(0.32f,0.22f,0.12f);
    glPointSize(2.f);
    for(int i=0;i<6;i++) ddaLine(120+i*8.f,65,127+i*8.f,65);
    glPointSize(1.f);
    // Cart body
    setColor(0.48f,0.28f,0.07f); fillRect(165,32,165,50);
    // Planks
    setColor(0.41f,0.24f,0.05f);
    for(int i=0;i<5;i++) fillRect(167+i*30.f,32,2,50);
    setColor(0.46f,0.26f,0.05f); fillRect(162,80,169,12);
    // Cargo: 3 large sacks
    setColor(0.72f,0.62f,0.42f);
    fillEllipse(198,86,26,18); fillEllipse(248,86,26,18); fillEllipse(298,86,26,18);
    setColor(0.48f,0.36f,0.16f);
    fillRect(194,99,10,5); fillRect(244,99,10,5); fillRect(294,99,10,5);
    // Driver
    setColor(0.22f,0.42f,0.62f); fillRect(166,84,20,28);
    setColor(0.70f,0.50f,0.35f); fillCircle(176,114,9);
    // Turban
    setColor(0.82f,0.66f,0.05f); fillEllipse(176,117,11,5);
    for(int i=0;i<3;i++) fillEllipse(176,117+i*3,(float)(11-i*2),3);
    // Whip (DDA)
    glPointSize(2.f); setColor(0.28f,0.16f,0.04f);
    ddaLine(186,108,218,134); glPointSize(1.f);
    // Wheels
    drawWheel(182,28,32,wheelAngle*0.58f,true);
    drawWheel(298,28,32,wheelAngle*0.58f,true);

    glPopMatrix();
}

// ─── Dust puffs ───────────────────────────────────────────────────
void drawDust(float x,float y){
    setColor(0.78f,0.68f,0.48f);
    for(int i=0;i<5;i++){
        float ox=sinf(gTime*3+i)*10, oy=cosf(gTime*2+i)*4;
        fillEllipse(x+i*13+ox,y+oy,6,3);
    }
}

// ── Decorative flags on stall roofs ───────────────────────────────
void drawFlags(){
    float positions[]={60,220,370,500,700,900,1080,1200};
    float colors[8][3]={{0.90f,0.10f,0.10f},{0.10f,0.30f,0.88f},
                        {0.10f,0.70f,0.20f},{0.88f,0.80f,0.08f},
                        {0.80f,0.10f,0.70f},{0.10f,0.70f,0.70f},
                        {0.90f,0.50f,0.10f},{0.50f,0.10f,0.80f}};
    float fw=sinf(flagWave)*6.f;
    for(int i=0;i<8;i++){
        float fx=positions[i], fy=375;
        // Flag pole (bresenham)
        setColor(0.40f,0.28f,0.10f);
        glPointSize(2.f);
        bresenhamLine((int)fx,(int)fy,(int)fx,(int)(fy+38));
        glPointSize(1.f);
        // Flag cloth
        setColor(colors[i][0],colors[i][1],colors[i][2]);
        glBegin(GL_TRIANGLES);
        glVertex2f(fx,fy+38); glVertex2f(fx+18+fw,fy+30); glVertex2f(fx,fy+22);
        glEnd();
    }
}

// ── Water pot and misc props ──────────────────────────────────────
void drawProps(){
    // Large clay water pot near left stall
    setColor(0.64f,0.30f,0.10f);
    fillEllipse(158,162,14,18);
    fillEllipse(158,176,12,5);
    setColor(0.75f,0.42f,0.18f); fillEllipse(158,168,9,4);
    midpointCircle(158,162,13);

    // Wooden bench (right side)
    setColor(0.50f,0.32f,0.10f);
    fillRect(1004,162,30,8);
    fillRect(1006,152,5,14); fillRect(1025,152,5,14);

    // Bamboo basket stacks
    setColor(0.68f,0.52f,0.22f);
    fillEllipse(310,262,18,10);
    fillEllipse(310,252,16,9);
    fillEllipse(310,242,14,8);
    setColor(0.55f,0.40f,0.15f);
    midpointCircle(310,262,18);
    midpointCircle(310,252,16);
    midpointCircle(310,242,14);
}

// ══════════════════════════════════════════════════════════════════
//  HUD (bottom only, minimal — no top banner)
// ══════════════════════════════════════════════════════════════════
void drawHUD(){
    setColor(0.06f,0.06f,0.06f); fillRect(0,0,WIN_W,22);
    setColor(0.68f,0.68f,0.68f);
    drawText(8,6,"ESC:Quit    SPACE:Pause/Resume    UP/DOWN:Speed",
             GLUT_BITMAP_HELVETICA_12);
    char sb[48];
    snprintf(sb,sizeof(sb),"HAT BAZAR — CG Project    Speed:%.1fx",gSpeed);
    setColor(0.90f,0.78f,0.18f);
    drawText(WIN_W/2-150.f,6,sb,GLUT_BITMAP_HELVETICA_12);
}

// ══════════════════════════════════════════════════════════════════
//  DISPLAY
// ══════════════════════════════════════════════════════════════════
void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawSky();
    // Sun
    float sx=110+150*cosf(sunAngle), sy=WIN_H-90+70*sinf(sunAngle)*0.3f;
    drawSun(sx,sy,30);
    // Clouds
    for(int i=0;i<3;i++) drawCloud(cloudX[i],500+i*22.f);
    // Birds
    for(int i=0;i<5;i++) drawBird(birdX[i],birdY[i],gTime*2+i);
    // Trees
    float txs[]={155,340,595,820,1060};
    float tsc[]={0.72f,0.85f,0.94f,0.78f,0.86f};
    for(int i=0;i<5;i++) drawTree(txs[i],370,tsc[i]);

    drawGround();
    drawFlags();
    drawProps();
    drawMarket();

    // Moving vehicles
    drawBullockCart(bullockX,155);   drawDust(bullockX+30,147);
    drawRickshaw(rickshawX,163);     drawDust(rickshawX+15,150);

    drawPedestrians();

    // Foreground dust
    setColor(0.66f,0.52f,0.30f);
    fillEllipse(WIN_W/2.f,137,330,7);

    drawHUD();
    glutSwapBuffers();
}

// ══════════════════════════════════════════════════════════════════
//  TIMER
// ══════════════════════════════════════════════════════════════════
void update(int){
    if(!gPaused){
        float s=gSpeed;
        gTime += 0.016f*s;
        rickshawX += 1.8f*s;  if(rickshawX > WIN_W+230) rickshawX=-260.f;
        bullockX  += 0.85f*s; if(bullockX  > WIN_W+490) bullockX=-530.f;
        for(int i=0;i<3;i++){cloudX[i]+=(0.20f+i*0.06f)*s;if(cloudX[i]>WIN_W+70)cloudX[i]=-320.f;}
        for(int i=0;i<5;i++){birdX[i]+=(0.75f+i*0.18f)*s;birdY[i]+=sinf(gTime+i)*0.28f;if(birdX[i]>WIN_W+30)birdX[i]=-70.f;}
        wheelAngle += 0.08f*s;
        rickLeg    += 0.09f*s;
        sunAngle   += 0.0008f*s;
        flagWave   += 0.05f*s;
    }
    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

void keyboard(unsigned char k,int,int){
    if(k==27) exit(0);
    if(k==' ') gPaused=!gPaused;
}
void specialKeys(int k,int,int){
    if(k==GLUT_KEY_UP   && gSpeed<5.f)   gSpeed+=0.25f;
    if(k==GLUT_KEY_DOWN && gSpeed>0.25f) gSpeed-=0.25f;
}
void reshape(int w,int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluOrtho2D(0,WIN_W,0,WIN_H);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(WIN_W,WIN_H);
    glutInitWindowPosition(50,30);
    glutCreateWindow("Hat-bazar with moving elements");
    glClearColor(0.34f,0.66f,0.92f,1.f);
    glEnable(GL_POINT_SMOOTH); glEnable(GL_LINE_SMOOTH); glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT,GL_NICEST);
    glHint(GL_POINT_SMOOTH_HINT,GL_NICEST);
    glPointSize(2.f);
    glutDisplayFunc(display); glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard); glutSpecialFunc(specialKeys);
    glutTimerFunc(16,update,0);
    printf("\n=== HAT BAZAR ===\n");
    printf("SPACE=Pause  UP/DOWN=Speed  ESC=Quit\n\n");
    glutMainLoop();
    return 0;
}

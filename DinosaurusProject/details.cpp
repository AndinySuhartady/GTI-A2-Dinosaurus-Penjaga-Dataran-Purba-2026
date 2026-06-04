#include "details.h"
#include "voxel.h"
#include "globals.h"
#include <GL/glut.h>
#include <cstdlib>
#include <cstdio>
#include <cmath>

// ================= SMALL DETAILS =================
void drawFruitPile(float x, float y, float z, float r, float g, float b) {
    drawVoxel(x,y,z,0.35f,0.35f,0.35f,r,g,b);
    drawVoxel(x+0.28f,y,z,0.35f,0.35f,0.35f,r*0.9f,g*0.9f,b);
    drawVoxel(x-0.28f,y,z,0.35f,0.35f,0.35f,r,g*0.8f,b);
    drawVoxel(x,y+0.25f,z,0.3f,0.3f,0.3f,r,g,b);
}

void drawWoodCrate(float x, float y, float z) {
    drawVoxel(x,y,z,1.6f,0.7f,1.4f,0.45f,0.28f,0.14f);
    drawVoxel(x,y+0.28f,z+0.55f,1.5f,0.08f,0.08f,0.62f,0.4f,0.2f);
    drawVoxel(x,y+0.28f,z-0.55f,1.5f,0.08f,0.08f,0.62f,0.4f,0.2f);
    drawFruitPile(x-0.3f,y+0.4f,z,0.9f,0.2f,0.1f);
    drawFruitPile(x+0.3f,y+0.42f,z,0.95f,0.7f,0.15f);
}

// ================= FOOD STORE (dengan animasi keruntuhan) =================
void drawStore(float cT) {
    float darkWoodR=0.30f, darkWoodG=0.18f, darkWoodB=0.10f;
    float woodR=0.46f, woodG=0.30f, woodB=0.16f;
    float t = (cT>1.2f)?1.2f:cT;

    drawVoxel(0.0f,0.2f,1.5f,10.0f,0.4f,5.5f,0.65f,0.58f,0.42f);
    glPushMatrix();
    if(t>0){float y=-5.0f*t*t; if(y<-3.0f)y=-3.0f; glTranslatef(0,y,t*-3.0f); glRotatef(t*-30.0f,1,0,0);}
    drawVoxel(0.0f,3.0f,-1.5f,9.0f,6.0f,0.7f,0.26f,0.17f,0.09f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=-5.0f*t*t; if(y<-3.0f)y=-3.0f; glTranslatef(-t*2.0f,y,t*-2.0f); glRotatef(t*-40.0f,1,0,1);}
    drawVoxel(-4.4f,3.2f,2.2f,0.9f,6.5f,0.9f,darkWoodR,darkWoodG,darkWoodB);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=-5.0f*t*t; if(y<-3.0f)y=-3.0f; glTranslatef(t*2.0f,y,t*-2.0f); glRotatef(t*-40.0f,1,0,-1);}
    drawVoxel(4.4f,3.2f,2.2f,0.9f,6.5f,0.9f,darkWoodR,darkWoodG,darkWoodB);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=-5.0f*t*t; if(y<-2.0f)y=-2.0f; glTranslatef(-t*1.5f,y,t*-2.5f); glRotatef(t*-50.0f,1,0,1);}
    drawVoxel(-1.7f,3.0f,1.6f,0.5f,5.0f,0.5f,darkWoodR,darkWoodG,darkWoodB);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=-5.0f*t*t; if(y<-2.0f)y=-2.0f; glTranslatef(t*1.5f,y,t*-2.5f); glRotatef(t*-50.0f,1,0,-1);}
    drawVoxel(1.7f,3.0f,1.6f,0.5f,5.0f,0.5f,darkWoodR,darkWoodG,darkWoodB);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=2.0f*t-8.0f*t*t; if(y<-5.0f)y=-5.0f; glTranslatef(0,y,t*-2.0f); glRotatef(t*-90.0f,1,0,0);}
    drawVoxel(0.0f,6.1f,2.0f,9.4f,0.7f,0.8f,woodR,woodG,woodB);
    drawVoxel(0.0f,5.4f,1.2f,8.5f,0.4f,0.6f,0.33f,0.20f,0.10f);
    drawVoxel(0.0f,5.9f,2.5f,6.8f,1.3f,0.35f,0.40f,0.24f,0.12f);
    drawVoxel(0.0f,6.35f,2.7f,6.9f,0.12f,0.08f,0.65f,0.46f,0.22f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=3.0f*t-6.0f*t*t; if(y<-6.0f)y=-6.0f; glTranslatef(0,y,t*-3.0f); glRotatef(t*-45.0f,1,0,0);}
    drawVoxel(0.0f,7.0f,1.8f,10.5f,1.2f,4.0f,0.12f,0.42f,0.08f);
    drawVoxel(0.0f,7.9f,1.5f,9.0f,0.9f,3.0f,0.16f,0.52f,0.10f);
    drawVoxel(0.0f,8.5f,1.2f,7.5f,0.7f,2.2f,0.20f,0.60f,0.14f);
    drawVoxel(-5.2f,6.8f,2.0f,1.2f,1.2f,1.2f,0.14f,0.48f,0.10f);
    drawVoxel(5.2f,6.8f,2.0f,1.2f,1.2f,1.2f,0.14f,0.48f,0.10f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=1.0f*t-8.0f*t*t; if(y<-2.0f)y=-2.0f; glTranslatef(-t*2.0f,y,t*-1.0f); glRotatef(t*70.0f,0,0,1); glRotatef(t*60.0f,1,0,0);}
    drawVoxel(-2.9f,2.0f,1.3f,2.0f,0.12f,1.6f,woodR,woodG,woodB);
    drawVoxel(-2.9f,3.8f,1.3f,2.0f,0.12f,1.6f,woodR,woodG,woodB);
    drawFruitPile(-3.4f,2.45f,1.2f,0.92f,0.24f,0.12f);
    drawFruitPile(-2.8f,2.45f,1.2f,0.95f,0.65f,0.10f);
    drawFruitPile(-2.2f,2.45f,1.2f,0.20f,0.65f,0.15f);
    drawFruitPile(-3.2f,4.2f,1.2f,0.20f,0.70f,0.20f);
    drawFruitPile(-2.5f,4.2f,1.2f,0.85f,0.35f,0.10f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=1.0f*t-8.0f*t*t; if(y<-2.0f)y=-2.0f; glTranslatef(t*2.0f,y,t*-1.0f); glRotatef(t*-70.0f,0,0,1); glRotatef(t*60.0f,1,0,0);}
    drawVoxel(2.9f,2.0f,1.3f,2.0f,0.12f,1.6f,woodR,woodG,woodB);
    drawVoxel(2.9f,3.8f,1.3f,2.0f,0.12f,1.6f,woodR,woodG,woodB);
    drawFruitPile(2.3f,2.45f,1.2f,0.92f,0.22f,0.10f);
    drawFruitPile(2.9f,2.45f,1.2f,0.95f,0.70f,0.12f);
    drawFruitPile(3.5f,2.45f,1.2f,0.18f,0.65f,0.18f);
    drawFruitPile(2.5f,4.2f,1.2f,0.96f,0.50f,0.08f);
    drawFruitPile(3.2f,4.2f,1.2f,0.90f,0.82f,0.18f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=2.0f*t-10.0f*t*t; if(y<-0.5f)y=-0.5f; glTranslatef(-t*2.0f,y,t*2.0f); glRotatef(t*120.0f,1,1,0);}
    drawWoodCrate(-4.2f,0.45f,3.4f);
    glPopMatrix();
    glPushMatrix();
    if(t>0){float y=2.0f*t-10.0f*t*t; if(y<-0.5f)y=-0.5f; glTranslatef(t*2.0f,y,t*2.0f); glRotatef(t*120.0f,-1,1,0);}
    drawWoodCrate(3.8f,0.45f,3.4f);
    glPopMatrix();
    drawVoxel(0.0f,0.45f,2.9f,1.8f,0.7f,1.5f,0.40f,0.26f,0.14f);
    drawFruitPile(-0.3f,0.9f,2.9f,0.22f,0.72f,0.22f);
    drawFruitPile(0.4f,0.9f,2.9f,0.92f,0.35f,0.10f);
}

void drawHungerLines(float x, float y, float z) {
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(x,y,z);
    glColor3f(1,1,1);
    float wiggle = sin(globalTime*10.0f)*0.1f;
    glBegin(GL_LINES);
    glVertex3f(0,0+wiggle,0); glVertex3f(0.5f,0.5f+wiggle,0);
    glVertex3f(0.2f,-0.2f+wiggle,0); glVertex3f(0.7f,0.3f+wiggle,0);
    glVertex3f(0.4f,-0.4f+wiggle,0); glVertex3f(0.9f,0.1f+wiggle,0);
    glEnd();
    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void drawRain(int amount) {
    glDisable(GL_LIGHTING);
    glColor3f(0.6f,0.7f,0.8f);
    glBegin(GL_LINES);
    srand((unsigned int)(globalTime*1000));
    for(int i=0;i<amount;i++){
        float x = (rand()%160)-80.0f;
        float y = (rand()%40)+2.0f;
        float z = (rand()%160)-80.0f;
        glVertex3f(x,y,z);
        glVertex3f(x-1.0f,y-3.0f,z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

void drawBlackOverlay(float alpha) {
    if(alpha<=0.0f) return;
    int w=glutGet(GLUT_WINDOW_WIDTH), h=glutGet(GLUT_WINDOW_HEIGHT);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0,w,0,h);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glDisable(GL_DEPTH_TEST); glDisable(GL_LIGHTING); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0,0,0,alpha);
    glBegin(GL_QUADS); glVertex2f(0,0); glVertex2f(w,0); glVertex2f(w,h); glVertex2f(0,h); glEnd();
    glDisable(GL_BLEND); glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
    glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
}

float tiptoeLift(float t, float start, float end) {
    if(t<start||t>end) return 0.0f;
    return fmaxf(0.0f, sin((t-start)*2.8f))*0.42f;
}
float headNodAngle(float t, float start, float end) {
    if(t<start||t>end) return 0.0f;
    return sin((t-start)*4.5f)*18.0f;
}

// ================= TEXTURE & SHADOW =================
void initTexture() {
    const int texWidth = 64, texHeight = 64;
    unsigned char texData[texHeight][texWidth][3];
    for (int i = 0; i < texHeight; i++) {
        for (int j = 0; j < texWidth; j++) {
            int c = ((((i & 0x8) == 0) ^ ((j & 0x8) == 0))) * 255;
            texData[i][j][0] = 0;
            texData[i][j][1] = 120 + c/3;
            texData[i][j][2] = 0;
        }
    }
    glGenTextures(1, &groundTex);
    glBindTexture(GL_TEXTURE_2D, groundTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texWidth, texHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, texData);
}

void glShadowProjection(float *l, float *e, float *n) {
    float d, c, mat[16];
    d = n[0]*l[0] + n[1]*l[1] + n[2]*l[2];
    c = e[0]*n[0] + e[1]*n[1] + e[2]*n[2] - d;
    mat[0] = l[0]*n[0]+c; mat[4] = n[1]*l[0]; mat[8] = n[2]*l[0]; mat[12] = -l[0]*c - l[0]*d;
    mat[1] = n[0]*l[1]; mat[5] = l[1]*n[1]+c; mat[9] = n[2]*l[1]; mat[13] = -l[1]*c - l[1]*d;
    mat[2] = n[0]*l[2]; mat[6] = n[1]*l[2]; mat[10] = l[2]*n[2]+c; mat[14] = -l[2]*c - l[2]*d;
    mat[3] = n[0]; mat[7] = n[1]; mat[11] = n[2]; mat[15] = -d;
    glMultMatrixf(mat);
}

void drawLakeWater() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_LIGHTING);
    glColor4f(0.0f, 0.4f, 0.65f, 0.65f);
    glBegin(GL_QUADS);
        glVertex3f(-25.0f, 0.05f, -25.0f);
        glVertex3f( 25.0f, 0.05f, -25.0f);
        glVertex3f( 25.0f, 0.05f,  25.0f);
        glVertex3f(-25.0f, 0.05f,  25.0f);
    glEnd();
    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);
}

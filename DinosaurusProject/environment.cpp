#include "environment.h"
#include "voxel.h"
#include "globals.h"
#include <cmath>

void drawPohon(float x, float z) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    drawVoxel(0.0f,2.0f,0.0f,1.0f,4.0f,1.0f,0.4f,0.25f,0.1f);
    drawVoxel(0.0f,0.3f,0.0f,1.6f,0.8f,1.6f,0.35f,0.2f,0.05f);
    drawVoxel(0.8f,4.0f,0.0f,0.6f,0.4f,0.4f,0.4f,0.25f,0.1f);
    drawVoxel(-0.8f,4.0f,0.0f,0.6f,0.4f,0.4f,0.4f,0.25f,0.1f);
    drawVoxel(0.0f,5.0f,0.0f,5.0f,1.5f,5.0f,0.0f,0.5f,0.0f);
    drawVoxel(0.0f,6.5f,0.0f,4.0f,1.5f,4.0f,0.1f,0.6f,0.0f);
    drawVoxel(0.0f,7.8f,0.0f,2.5f,1.2f,2.5f,0.2f,0.7f,0.0f);
    drawVoxel(0.0f,8.8f,0.0f,1.2f,1.0f,1.2f,0.3f,0.8f,0.0f);
    drawVoxel(1.2f,0.3f,1.2f,0.8f,0.8f,0.8f,0.0f,0.45f,0.0f);
    drawVoxel(-1.2f,0.3f,-1.2f,0.8f,0.8f,0.8f,0.0f,0.45f,0.0f);
    glPopMatrix();
}

void drawPohonRot(float x, float z, float rotZ) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    glRotatef(rotZ,0,0,1);
    drawVoxel(0.0f,2.0f,0.0f,1.0f,4.0f,1.0f,0.4f,0.25f,0.1f);
    drawVoxel(0.0f,0.3f,0.0f,1.6f,0.8f,1.6f,0.35f,0.2f,0.05f);
    drawVoxel(0.8f,4.0f,0.0f,0.6f,0.4f,0.4f,0.4f,0.25f,0.1f);
    drawVoxel(-0.8f,4.0f,0.0f,0.6f,0.4f,0.4f,0.4f,0.25f,0.1f);
    drawVoxel(0.0f,5.0f,0.0f,5.0f,1.5f,5.0f,0.0f,0.5f,0.0f);
    drawVoxel(0.0f,6.5f,0.0f,4.0f,1.5f,4.0f,0.1f,0.6f,0.0f);
    drawVoxel(0.0f,7.8f,0.0f,2.5f,1.2f,2.5f,0.2f,0.7f,0.0f);
    drawVoxel(0.0f,8.8f,0.0f,1.2f,1.0f,1.2f,0.3f,0.8f,0.0f);
    glPopMatrix();
}

void drawPohonBesar(float x, float z, float fallAngle) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    glRotatef(-fallAngle,0,0,1);
    drawVoxel(0.0f,4.5f,0.0f,1.5f,9.0f,1.5f,0.35f,0.22f,0.08f);
    drawVoxel(0.0f,0.5f,0.0f,2.2f,1.0f,2.2f,0.30f,0.18f,0.05f);
    drawVoxel(1.5f,1.0f,0.0f,0.8f,0.4f,0.8f,0.30f,0.18f,0.05f);
    drawVoxel(-1.5f,1.0f,0.0f,0.8f,0.4f,0.8f,0.30f,0.18f,0.05f);
    drawVoxel(0.0f,1.0f,1.5f,0.8f,0.4f,0.8f,0.30f,0.18f,0.05f);
    drawVoxel(0.0f,1.0f,-1.5f,0.8f,0.4f,0.8f,0.30f,0.18f,0.05f);
    drawVoxel(1.2f,7.5f,0.0f,0.8f,0.4f,0.6f,0.35f,0.22f,0.08f);
    drawVoxel(-1.2f,7.5f,0.0f,0.8f,0.4f,0.6f,0.35f,0.22f,0.08f);
    drawVoxel(0.0f,9.5f,0.0f,8.0f,2.0f,8.0f,0.02f,0.40f,0.02f);
    drawVoxel(0.0f,11.5f,0.0f,7.0f,2.0f,7.0f,0.05f,0.50f,0.05f);
    drawVoxel(0.0f,13.0f,0.0f,5.5f,1.8f,5.5f,0.10f,0.58f,0.08f);
    drawVoxel(0.0f,14.5f,0.0f,4.0f,1.5f,4.0f,0.15f,0.65f,0.10f);
    drawVoxel(0.0f,15.8f,0.0f,2.5f,1.2f,2.5f,0.20f,0.72f,0.12f);
    drawVoxel(0.0f,16.8f,0.0f,1.5f,1.0f,1.5f,0.25f,0.78f,0.15f);
    glPopMatrix();
}

void drawPohonSekitarBesar(float bx, float bz, float petak) {
    drawPohon(bx-2.0f*petak, bz);
    drawPohon(bx-2.0f*petak, bz+petak);
    drawPohon(bx+2.0f*petak, bz);
    drawPohon(bx-petak, bz+2.0f*petak);
    drawPohon(bx, bz+2.0f*petak);
    drawPohon(bx+petak, bz+2.0f*petak);
    drawPohon(bx+2.0f*petak, bz-2.0f*petak);
}

void drawAwan(float x, float y, float z, float scale, bool isStorm) {
    glPushMatrix();
    glTranslatef(x + sin(cloudMove)*1.5f, y, z);
    glScalef(scale,scale,scale);
    glDisable(GL_LIGHTING);
    float col = isStorm ? 0.3f : 1.0f;
    drawVoxel(0.0f,0.0f,0.0f,2.5f,1.0f,1.5f,col,col,col);
    drawVoxel(1.2f,0.5f,0.2f,1.5f,1.2f,1.2f,col*0.85f,col*0.85f,col*0.85f);
    drawVoxel(-1.2f,0.3f,-0.2f,1.8f,1.2f,1.3f,col*0.9f,col*0.9f,col*0.9f);
    drawVoxel(0.5f,0.6f,-0.5f,1.5f,1.5f,1.5f,col*0.95f,col*0.95f,col*0.95f);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

void drawBatu(float x, float y, float z, float scale) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(scale,scale,scale);
    drawVoxel(0.0f,0.5f,0.0f,1.5f,0.8f,1.2f,0.5f,0.5f,0.5f);
    drawVoxel(0.5f,0.4f,0.5f,1.2f,0.6f,1.0f,0.45f,0.45f,0.45f);
    drawVoxel(-0.6f,0.3f,-0.4f,1.0f,0.5f,1.0f,0.55f,0.55f,0.55f);
    glPopMatrix();
}

void drawTelur(float x, float z, float yOff, float scale) {
    glPushMatrix();
    glTranslatef(x, yOff, z);
    glScalef(scale,scale,scale);
    float r=0.92f,g=0.85f,b=0.65f;
    drawVoxel(0.0f,0.0f,0.0f,0.6f,0.3f,0.6f,r,g,b);
    drawVoxel(0.0f,0.3f,0.0f,1.0f,0.4f,1.0f,r,g,b);
    drawVoxel(0.0f,0.8f,0.0f,1.4f,0.5f,1.4f,r,g,b);
    drawVoxel(0.0f,1.3f,0.0f,1.6f,0.6f,1.6f,r,g,b);
    drawVoxel(0.0f,1.9f,0.0f,1.4f,0.5f,1.4f,r,g,b);
    drawVoxel(0.0f,2.4f,0.0f,1.0f,0.4f,1.0f,r,g,b);
    drawVoxel(0.0f,2.8f,0.0f,0.6f,0.3f,0.6f,r,g,b);
    glPopMatrix();
}

void drawBukit(float x, float z) {
    glPushMatrix();
    glTranslatef(x,0.0f,z);
    drawVoxel(0.0f,1.5f,0.0f,8.0f,3.0f,8.0f,0.45f,0.38f,0.28f);
    drawVoxel(0.0f,3.5f,0.0f,6.0f,2.5f,6.0f,0.50f,0.42f,0.30f);
    drawVoxel(0.0f,5.0f,0.0f,4.0f,2.0f,4.0f,0.55f,0.48f,0.32f);
    glPopMatrix();
}

void drawTerasDepanFoodShop(float storeX, float storeZ) {
    float woodR=0.52f,woodG=0.36f,woodB=0.20f;
    float zMulai = storeZ+1.0f, zAkhir = storeZ+1.0f+3.0f*10.0f;
    float xKiri = storeX-6.5f, xKanan = storeX+6.5f;
    glDisable(GL_LIGHTING);
    glColor3f(woodR,woodG,woodB);
    glBegin(GL_QUADS);
    glVertex3f(xKiri,0.08f,zMulai); glVertex3f(xKanan,0.08f,zMulai);
    glVertex3f(xKanan,0.08f,zAkhir); glVertex3f(xKiri,0.08f,zAkhir);
    glEnd();
    glEnable(GL_LIGHTING);
    drawVoxel(storeX,0.18f,(zMulai+zAkhir)*0.5f,(xKanan-xKiri),0.2f,(zAkhir-zMulai),woodR,woodG,woodB);
}

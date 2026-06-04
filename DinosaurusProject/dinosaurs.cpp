#include "dinosaurs.h"
#include "voxel.h"
#include "globals.h"
#include <cmath>

void drawTRex(float stepAngle, float jAngle, bool isTalking, bool holdTree, float headTilt, float bodyLift) {
    glPushMatrix();
    glTranslatef(0.0f, bodyLift + fabs(sin(stepAngle)) * 0.15f, 0.0f);
    drawVoxel(0.0f,0.0f,0.0f,3.0f,1.6f,1.8f,0.4f,0.9f,0.0f);
    glPushMatrix();
    if(holdTree){
        glTranslatef(1.4f,0.9f,0.0f);
        glRotatef(28.0f,0,0,1);
        glTranslatef(-1.4f,-0.9f,0.0f);
        glTranslatef(0.6f,0.35f,0.0f);
    }
    drawVoxel(1.4f,0.9f,0.0f,1.0f,1.0f,1.2f,0.4f,0.9f,0.0f);
    float jaw = (isTalking || holdTree) ? (holdTree ? -38.0f : (sin(globalTime*12.0f)*0.5f+0.5f)*-20.0f) : jAngle;
    glPushMatrix();
    glTranslatef(1.9f,1.4f,0.0f);
    glRotatef(headTilt,0,0,1);
    glTranslatef(-1.9f,-1.4f,0.0f);
    drawVoxel(2.2f,2.0f,0.0f,2.2f,1.0f,1.6f,0.4f,0.9f,0.0f,true);
    drawVoxel(2.6f,1.5f,0.7f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    drawVoxel(3.1f,1.5f,0.7f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    drawVoxel(2.6f,1.5f,-0.7f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    drawVoxel(3.1f,1.5f,-0.7f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    glPushMatrix();
    glTranslatef(1.1f,1.5f,0.0f);
    glRotatef(jaw*0.5f,0,0,1);
    glTranslatef(-1.1f,-1.5f,0.0f);
    drawVoxel(2.2f,1.3f,0.0f,2.0f,0.4f,1.4f,0.4f,0.9f,0.0f,false);
    drawVoxel(2.9f,1.5f,0.6f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    drawVoxel(2.9f,1.5f,-0.6f,0.15f,0.3f,0.15f,0.9f,0.9f,0.9f);
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();
    drawVoxel(-2.0f,-0.2f,0.0f,1.6f,0.8f,1.2f,0.3f,0.7f,0.0f);
    float posX[4]={-0.9f,-0.9f,1.0f,1.0f}, posZ[4]={0.7f,-0.7f,0.7f,-0.7f};
    for(int i=0;i<4;i++){
        glPushMatrix();
        glTranslatef(posX[i],-0.8f,posZ[i]);
        float ayun = (i==0||i==3) ? sin(stepAngle*2.0f)*20.0f : -sin(stepAngle*2.0f)*20.0f;
        glRotatef(ayun,0,0,1);
        drawVoxel(0,-0.5f,0,0.8f,1.0f,0.8f,0.4f,0.9f,0.0f);
        drawVoxel(0,-1.2f,0,0.9f,0.4f,0.9f,0.25f,0.25f,0.25f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawQuetzalcoatlus(float wingAngle, float jAngle, bool isTalking, bool holdEgg) {
    float jaw = isTalking ? (sin(globalTime*15.0f)*0.5f+0.5f)*-18.0f : (holdEgg ? -15.0f : jAngle);
    glPushMatrix();
    glTranslatef(0.0f, sin(wingAngle*0.5f)*0.5f, 0.0f);
    drawVoxel(0.0f,0.0f,0.0f,2.5f,1.2f,1.2f,1.0f,0.5f,0.0f);
    drawVoxel(1.2f,0.6f,0.0f,0.8f,1.2f,0.8f,1.0f,0.5f,0.0f);
    drawVoxel(1.8f,1.5f,0.0f,0.7f,1.5f,0.7f,1.0f,0.5f,0.0f);
    drawVoxel(2.4f,2.8f,0.0f,0.6f,1.8f,0.6f,1.0f,0.5f,0.0f);
    drawVoxel(2.8f,3.8f,0.0f,1.2f,1.0f,0.8f,1.0f,0.5f,0.0f,true);
    drawVoxel(4.5f,3.7f,0.0f,3.5f,0.4f,0.6f,1.0f,0.8f,0.0f);
    glPushMatrix();
    glTranslatef(2.8f,3.5f,0.0f);
    glRotatef(jaw,0,0,1);
    glTranslatef(-2.8f,-3.5f,0.0f);
    drawVoxel(4.2f,3.4f,0.0f,3.0f,0.3f,0.5f,1.0f,0.8f,0.0f);
    if(holdEgg) drawVoxel(5.5f,3.35f,0.0f,0.5f,0.7f,0.5f,0.92f,0.85f,0.65f);
    glPopMatrix();
    drawVoxel(2.0f,4.4f,0.0f,0.4f,1.2f,0.4f,1.0f,0.7f,0.0f);
    drawVoxel(-1.8f,0.0f,0.0f,1.2f,0.4f,0.6f,1.0f,0.5f,0.0f);
    float flap = sin(wingAngle)*30.0f;
    glPushMatrix(); glTranslatef(0.0f,0.2f,0.6f); glRotatef(flap,1,0,0); drawVoxel(0.0f,0.0f,2.0f,2.0f,0.2f,4.0f,1.0f,0.6f,0.1f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,0.2f,-0.6f); glRotatef(-flap,1,0,0); drawVoxel(0.0f,0.0f,-2.0f,2.0f,0.2f,4.0f,1.0f,0.6f,0.1f); glPopMatrix();
    glPopMatrix();
}

void drawTriceratops(float stepAngle, float jAngle, bool isTalking, bool holdEgg, float bodyLift) {
    float jaw = isTalking ? (sin(globalTime*15.0f)*0.5f+0.5f)*-20.0f : (holdEgg ? -18.0f : jAngle);
    glPushMatrix();
    float bobbing = bodyLift + fabs(sin(stepAngle))*0.12f;
    glTranslatef(0.0f, bobbing, 0.0f);
    drawVoxel(0.0f,0.0f,0.0f,3.5f,2.0f,2.0f,0.8f,0.1f,0.1f);
    drawVoxel(1.8f,0.5f,0.0f,1.0f,1.2f,1.5f,0.8f,0.1f,0.1f);
    glPushMatrix();
    glRotatef(sin(stepAngle)*2.0f,0,0,1);
    drawVoxel(2.3f,1.5f,0.0f,0.3f,2.5f,2.5f,0.85f,0.3f,0.0f);
    drawVoxel(2.7f,1.0f,0.0f,1.5f,1.0f,1.4f,0.8f,0.1f,0.1f,true);
    drawVoxel(3.2f,0.6f,0.0f,1.0f,0.6f,1.0f,0.8f,0.1f,0.1f);
    drawVoxel(2.9f,1.6f,0.4f,0.3f,0.8f,0.3f,0.9f,0.8f,0.6f);
    drawVoxel(2.9f,1.6f,-0.4f,0.3f,0.8f,0.3f,0.9f,0.8f,0.6f);
    drawVoxel(3.5f,1.0f,0.0f,0.3f,0.5f,0.3f,0.9f,0.8f,0.6f);
    glPushMatrix();
    glTranslatef(1.95f,0.6f,0.0f);
    glRotatef(jaw,0,0,1);
    glTranslatef(-1.95f,-0.6f,0.0f);
    drawVoxel(2.7f,0.3f,0.0f,1.3f,0.4f,1.2f,0.8f,0.1f,0.1f);
    drawVoxel(3.2f,0.15f,0.0f,0.8f,0.3f,0.8f,0.8f,0.1f,0.1f);
    if(holdEgg) drawVoxel(3.8f,0.35f,0.0f,0.45f,0.65f,0.45f,0.92f,0.85f,0.65f);
    glPopMatrix();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-1.75f,0.2f,0.0f);
    glRotatef(sin(stepAngle*0.5f)*5.0f,0,1,0);
    drawVoxel(-0.75f,0.0f,0.0f,2.5f,0.8f,1.0f,0.8f,0.1f,0.1f);
    glPopMatrix();
    float legX[4]={-1.0f,-1.0f,1.2f,1.2f}, legZ[4]={0.7f,-0.7f,0.7f,-0.7f};
    for(int i=0;i<4;i++){
        glPushMatrix();
        glTranslatef(legX[i],-0.6f,legZ[i]);
        float ayun = (i==0||i==3) ? sin(stepAngle*1.5f)*20.0f : -sin(stepAngle*1.5f)*20.0f;
        glRotatef(ayun,0,0,1);
        drawVoxel(0,-0.6f,0,0.8f,1.2f,0.8f,0.8f,0.1f,0.1f);
        drawVoxel(0,-1.2f,0,0.9f,0.4f,0.9f,0.3f,0.3f,0.3f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawMesosaurus(float animStep, float x, float z, float rotY, bool hasNecklace) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(rotY, 0, 1, 0);
    
    float bobbing = sin(animStep * 0.1f) * 0.1f;
    float swing = sin(animStep * 0.1f) * 20.0f;
    glTranslatef(0.0f, bobbing, 0.0f);
    
    // Tubuh utama
    drawVoxel(0.0f, 0.0f, 0.0f, 3.5f, 1.6f, 1.8f, 0.0f, 0.45f, 0.9f);
    drawVoxel(0.0f, -0.6f, 0.0f, 3.6f, 0.6f, 1.9f, 0.85f, 0.75f, 0.55f);
    drawVoxel(2.0f, 0.3f, 0.0f, 1.0f, 1.0f, 1.2f, 0.0f, 0.45f, 0.9f);
    drawVoxel(2.0f, -0.2f, 0.0f, 1.1f, 0.6f, 1.3f, 0.85f, 0.75f, 0.55f);
    drawVoxel(2.8f, 1.0f, 0.0f, 1.6f, 1.2f, 1.0f, 0.0f, 0.45f, 0.9f, true);
    drawVoxel(3.6f, 0.8f, 0.0f, 0.8f, 0.8f, 0.8f, 0.0f, 0.45f, 0.9f);
    drawVoxel(3.6f, 0.5f, 0.0f, 0.9f, 0.4f, 0.9f, 0.85f, 0.75f, 0.55f);
    drawVoxel(-2.5f, 0.0f, 0.0f, 2.0f, 0.8f, 1.2f, 0.0f, 0.45f, 0.9f);
    drawVoxel(-3.5f, -0.2f, 0.0f, 1.0f, 0.4f, 0.8f, 0.0f, 0.45f, 0.9f);
    
    // Sirip depan
    glPushMatrix();
    glTranslatef(1.2f, -1.0f, 0.7f);
    glRotatef(swing, 0, 1, 0);
    drawVoxel(0.4f, 0.0f, 0.0f, 1.2f, 0.3f, 1.0f, 0.0f, 0.45f, 0.9f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.2f, -1.0f, -0.7f);
    glRotatef(-swing, 0, 1, 0);
    drawVoxel(0.4f, 0.0f, 0.0f, 1.2f, 0.3f, 1.0f, 0.0f, 0.45f, 0.9f);
    glPopMatrix();
    
    // Sirip belakang
    glPushMatrix();
    glTranslatef(-0.8f, -1.0f, 0.7f);
    glRotatef(-swing, 0, 1, 0);
    drawVoxel(0.3f, 0.0f, 0.0f, 1.0f, 0.3f, 0.8f, 0.0f, 0.45f, 0.9f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-0.8f, -1.0f, -0.7f);
    glRotatef(swing, 0, 1, 0);
    drawVoxel(0.3f, 0.0f, 0.0f, 1.0f, 0.3f, 0.8f, 0.0f, 0.45f, 0.9f);
    glPopMatrix();
    
    // Kalung
    if (hasNecklace) {
        glPushMatrix();
        glTranslatef(1.2f, 0.6f, 0.0f);
        drawVoxel(0.0f, 0.0f, 0.0f, 1.2f, 0.2f, 0.2f, 1.0f, 0.2f, 0.2f);
        drawVoxel(0.4f, -0.3f, 0.0f, 0.2f, 0.4f, 0.2f, 1.0f, 0.2f, 0.2f);
        drawVoxel(-0.4f, -0.3f, 0.0f, 0.2f, 0.4f, 0.2f, 1.0f, 0.2f, 0.2f);
        drawVoxel(0.0f, -0.6f, 0.0f, 0.5f, 0.3f, 0.3f, 1.0f, 0.8f, 0.0f);
        glPopMatrix();
    }
    glPopMatrix();
}

#include "text.h"
#include "globals.h"
#include <GL/glut.h>
#include <cstdio>

void drawText2D(const char* text, float x, float y) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    gluOrtho2D(0,w,0,h);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    int textLen=0;
    for(int i=0;text[i]!='\0';i++) textLen+=glutBitmapWidth(GLUT_BITMAP_HELVETICA_18,text[i]);
    glColor4f(0,0,0,0.7f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glVertex2f(x-10,y-10); glVertex2f(x+textLen+10,y-10);
    glVertex2f(x+textLen+10,y+25); glVertex2f(x-10,y+25);
    glEnd();
    glDisable(GL_BLEND);
    glColor3f(1,1,1);
    glRasterPos2f(x,y);
    for(int i=0;text[i]!='\0';i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,text[i]);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void drawText2DCenter(const char* text, float ty) {
    int w=glutGet(GLUT_WINDOW_WIDTH), h=glutGet(GLUT_WINDOW_HEIGHT);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0,w,0,h);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    int textLen=0; for(int i=0;text[i]!='\0';i++) textLen+=glutBitmapWidth(GLUT_BITMAP_HELVETICA_18,text[i]);
    float tx=(w-textLen)/2.0f;
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0,0,0,0.75f);
    glBegin(GL_QUADS);
    glVertex2f(tx-12,ty-8); glVertex2f(tx+textLen+12,ty-8);
    glVertex2f(tx+textLen+12,ty+26); glVertex2f(tx-12,ty+26);
    glEnd();
    glDisable(GL_BLEND);
    glColor3f(1,1,0.9f); glRasterPos2f(tx,ty);
    for(int i=0;text[i]!='\0';i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,text[i]);
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
    glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
}

void drawTimeframe() {
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0,2560,0,1080);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glColor3f(0,0,0);
    glBegin(GL_QUADS);
    glVertex2f(20,1000); glVertex2f(300,1000); glVertex2f(300,1050); glVertex2f(20,1050);
    glEnd();
    char timeStr[50]; snprintf(timeStr,sizeof(timeStr),"Time: %.1f s",globalTime);
    glColor3f(1,1,0); glRasterPos2f(30,1015);
    for(int i=0;timeStr[i]!='\0';i++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,timeStr[i]);
    glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
}

#include "voxel.h"
#include <GL/glut.h>

void drawVoxel(float x, float y, float z, float sx, float sy, float sz, float r, float g, float b, bool eye) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glColor3f(r, g, b);
    glutSolidCube(1.0);
    if (eye) {
        glDisable(GL_LIGHTING);
        glColor3f(0,0,0);
        glPushMatrix(); glTranslatef(0.2f, 0.15f, 0.51f); glScalef(0.2f,0.25f,0.1f); glutSolidCube(1); glPopMatrix();
        glPushMatrix(); glTranslatef(0.2f, 0.15f,-0.51f); glScalef(0.2f,0.25f,0.1f); glutSolidCube(1); glPopMatrix();
        glEnable(GL_LIGHTING);
    }
    glPopMatrix();
}

void drawVoxelRot(float x, float y, float z, float sx, float sy, float sz, float rotX, float rotY, float rotZ, float r, float g, float b, bool eye) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotX,1,0,0); glRotatef(rotY,0,1,0); glRotatef(rotZ,0,0,1);
    glScalef(sx, sy, sz);
    glColor3f(r,g,b);
    glutSolidCube(1);
    if(eye) {
        glDisable(GL_LIGHTING);
        glColor3f(0,0,0);
        glPushMatrix(); glTranslatef(0.3f,0.2f,0.51f); glScalef(0.2f,0.2f,0.05f); glutSolidCube(1); glPopMatrix();
        glPushMatrix(); glTranslatef(0.3f,0.2f,-0.51f); glScalef(0.2f,0.2f,0.05f); glutSolidCube(1); glPopMatrix();
        glEnable(GL_LIGHTING);
    }
    glPopMatrix();
}

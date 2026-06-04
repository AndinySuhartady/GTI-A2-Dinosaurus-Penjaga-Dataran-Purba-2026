#include "globals.h"
#include "scenes.h"
#include "environment.h"
#include "text.h"
#include "details.h"
#include "voxel.h"
#include "dinosaurs.h"
#include <GL/glut.h>
#include <cstdlib>
#include <ctime>

// ================= DISPLAY =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Scene switching berdasarkan globalTime
    if(globalTime < 25.0f) currentScene = 1;
    else if(globalTime < 65.0f) currentScene = 2;
    else if(globalTime < 175.0f) currentScene = 3;
    else if(globalTime < 230.0f) currentScene = 5;
    else if(globalTime < 290.0f) currentScene = 6;
    else if(globalTime < 346.0f) currentScene = 7;
    else if(globalTime < 401.0f) currentScene = 8;
    else currentScene = 9;

    // Untuk Scene 1-3, gunakan kamera Lerp
    if(currentScene == 1 || currentScene == 2 || currentScene == 3) {
        camX += (targetCamX - camX) * 0.04f;
        camY += (targetCamY - camY) * 0.04f;
        camZ += (targetCamZ - camZ) * 0.04f;
        lookX += (targetLookX - lookX) * 0.04f;
        lookY += (targetLookY - lookY) * 0.04f;
        lookZ += (targetLookZ - lookZ) * 0.04f;
        gluLookAt(camX, camY, camZ, lookX, lookY, lookZ, 0, 1, 0);
    } else {
        glLoadIdentity();
    }

    // Render lantai dasar untuk scene 1-4
    if(currentScene == 1 || currentScene == 2 || currentScene == 3) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, groundTex);
        glDisable(GL_LIGHTING);
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glTexCoord2f(0,0); glVertex3f(-70,0,-70);
        glTexCoord2f(30,0); glVertex3f(70,0,-70);
        glTexCoord2f(30,30); glVertex3f(70,0,70);
        glTexCoord2f(0,30); glVertex3f(-70,0,70);
        glEnd();
        glEnable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        drawPohon(-15,-15); drawPohon(15,-10); drawPohon(-16,18); drawPohon(20,18);
        drawPohon(-25,-5); drawPohon(22,-20); drawPohon(-35,10); drawPohon(-30,-25);
        drawPohon(35,5); drawPohon(40,-15); drawPohon(0,-25); drawPohon(-10,-30);
        drawBatu(-12,0,12,1.5); drawBatu(18,0,8,1); drawBatu(-20,0,-12,2); drawBatu(30,0,-5,1.2);
        drawAwan(-20,20,-30,2,false); drawAwan(15,25,-40,3,false);
        drawAwan(40,18,-20,2.5,false); drawAwan(-40,22,-10,2.8,false);
    }

    // Jalankan scene
    if(currentScene == 1) runScene1(globalTime);
    else if(currentScene == 2) runScene2(globalTime);
    else if(currentScene == 3) runScene3Dan4(globalTime);
    else if(currentScene == 5) runScene5(globalTime);
    else if(currentScene == 6) runScene6(globalTime);
    else if(currentScene == 7) runScene7(globalTime);
    else if(currentScene == 8) runScene8(globalTime);
    else if(currentScene == 9) runScene9(globalTime);

    glutSwapBuffers();
}

// ================= TIMER =================
void timer(int val) {
    float now = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    deltaTime = now - lastFrame;
    if(deltaTime > 0.033f) deltaTime = 0.033f;
    lastFrame = now;
    float maxTime = 410.0f;
    if(now > maxTime) globalTime = maxTime;
    else globalTime = now;

    stepAngle += 0.03f;
    wingAngle += 0.08f;
    cloudMove += 0.005f;

    if(currentScene == 1){
        if(globalTime < 10.0f) pteroX += 0.025f;
        pteroY = 5.0f + sin(wingAngle*0.5f)*0.25f;
        pteroZ = 0.0f;
        if(pteroX > 25.0f) pteroX = -25.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ================= INIT =================
void init() {
    int idx = 0;
    for(int i = 0; i < 300; i++) {
        float tx, tz;
        bool in_clearing;
        do {
            tx = -65.0f + (rand() % 130);
            tz = -65.0f + (rand() % 130);
            in_clearing = (tx > -30.0f && tx < 40.0f && tz > -15.0f && tz < 30.0f);
        } while(in_clearing);
        tree[idx].x = tx;
        tree[idx].z = tz;
        idx++;
    }
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    initTexture();
    glClearColor(0.4f,0.7f,1.0f,1.0f);
    GLfloat light_pos[] = {15.0f,25.0f,10.0f,1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    srand(61);
}

void reshape(int w, int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w/h, 1.0, 150.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("CinematicUniverse - Full Scene 1 to 8 Integrated");
    init();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

void drawPohon(float x, float z);
void drawPohonRot(float x, float z, float rotZ);
void drawPohonBesar(float x, float z, float fallAngle);
void drawPohonSekitarBesar(float bx, float bz, float petak);
void drawAwan(float x, float y, float z, float scale, bool isStorm = false);
void drawBatu(float x, float y, float z, float scale);
void drawTelur(float x, float z, float yOff = 0.46f, float scale = 0.6f);
void drawBukit(float x, float z);
void drawTerasDepanFoodShop(float storeX, float storeZ);

#endif

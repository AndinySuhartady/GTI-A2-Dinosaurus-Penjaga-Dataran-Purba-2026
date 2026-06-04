#ifndef DETAILS_H
#define DETAILS_H

void drawFruitPile(float x, float y, float z, float r, float g, float b);
void drawWoodCrate(float x, float y, float z);
void drawStore(float cT);
void drawHungerLines(float x, float y, float z);
void drawRain(int amount);
void drawBlackOverlay(float alpha);
float tiptoeLift(float t, float start, float end);
float headNodAngle(float t, float start, float end);
void initTexture();
void glShadowProjection(float *l, float *e, float *n);
void drawLakeWater();

#endif

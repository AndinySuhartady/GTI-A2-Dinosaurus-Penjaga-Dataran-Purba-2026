#ifndef DINOSAURS_H
#define DINOSAURS_H

void drawTRex(float stepAngle, float jAngle = 0.0f, bool isTalking = false, bool holdTree = false, float headTilt = 0.0f, float bodyLift = 0.0f);
void drawQuetzalcoatlus(float wingAngle, float jAngle = 0.0f, bool isTalking = false, bool holdEgg = false);
void drawTriceratops(float stepAngle, float jAngle = 0.0f, bool isTalking = false, bool holdEgg = false, float bodyLift = 0.0f);
void drawMesosaurus(float animStep, float x, float z, float rotY, bool hasNecklace = false);

#endif

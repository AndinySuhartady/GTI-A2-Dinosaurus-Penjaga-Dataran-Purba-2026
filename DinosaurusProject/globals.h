#ifndef GLOBALS_H
#define GLOBALS_H

#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <cstdio>
#include <ctime>

// Time management
extern float globalTime;
extern float deltaTime;
extern float lastFrame;

// Scene control
extern int currentScene;

// Scene 1-4 camera Lerp
extern float camX, camY, camZ;
extern float lookX, lookY, lookZ;
extern float targetCamX, targetCamY, targetCamZ;
extern float targetLookX, targetLookY, targetLookZ;

// Scene 1-2 pterodactyl
extern float pteroX, pteroY, pteroZ;
extern bool isTalking;
extern bool scene2Initialized;

// Scene 5-8 assets
struct Tree { float x, z; };
extern Tree tree[300];

enum Mood { SAD, NORMAL, ANGRY };
enum State { IDLE, WALKING };

struct Camera5 {
    float x, y, z;
    float targetX, targetY, targetZ;
};
extern Camera5 cam5;

struct Dino {
    float pos_x, pos_y, pos_z, anim_speed, rot;
    Mood mood;
    State state;
};
extern Dino trex5;
extern Dino raptor;
extern Dino ptero5;

struct FallingTree { float x, z, rotZ; };
extern FallingTree fallingTree;

// Scene 7 & 8 constants
extern const float BIG_TREE_X, BIG_TREE_Z;
extern const float TREX_HOLD_X;
extern const float EGG1_X, EGG1_Z;
extern const float EGG2_X, EGG2_Z;
extern const float TRICE_START_X, TRICE_Z;
extern const float QUETZ_START_X, QUETZ_START_Y;
extern const float TREX_START_X, TREX_Z;
extern const float TREE_HELD_ANGLE;
extern const float STORE_X, STORE_Z;
extern const float TRICE8_X, TRICE8_Z;
extern const float TREX8_X, TREX8_Z;
extern const float NEST_CX, NEST_CZ;

extern float scene7Time, scene8Time;
extern bool scene5Initialized;

// Global animation angles
extern float stepAngle, wingAngle, cloudMove;

// Texture
extern GLuint groundTex;

#endif

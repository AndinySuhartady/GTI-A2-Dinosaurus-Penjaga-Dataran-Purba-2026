#include "globals.h"

// Time management
float globalTime = 0.0f;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Scene control
int currentScene = 1;

// Scene 1-4 camera Lerp
float camX = 0.0f, camY = 10.0f, camZ = 22.0f;
float lookX = 0.0f, lookY = 3.5f, lookZ = 0.0f;
float targetCamX = 0.0f, targetCamY = 10.0f, targetCamZ = 22.0f;
float targetLookX = 0.0f, targetLookY = 3.5f, targetLookZ = 0.0f;

// Scene 1-2 pterodactyl
float pteroX = -15.0f, pteroY = 5.0f, pteroZ = 0.0f;
bool isTalking = false;
bool scene2Initialized = false;

// Scene 5-8 assets
Tree tree[300];

Camera5 cam5 = {1, 2, 15, 1, 0, 0};

Dino trex5 = {-15, 1.4f, 0, 1.0f, 0, SAD, WALKING};
Dino raptor = {25, 1.4f, 0, 0.5f, 180, NORMAL, IDLE};
Dino ptero5 = {28, 5.0f, -5, 0.5f, 180, NORMAL, IDLE};

FallingTree fallingTree = {12, 0, 0};

// Scene 7 & 8 constants
const float BIG_TREE_X = 8.0f, BIG_TREE_Z = 5.0f;
const float TREX_HOLD_X = BIG_TREE_X - 2.35f;
const float EGG1_X = 6.5f, EGG1_Z = 5.8f;
const float EGG2_X = 9.2f, EGG2_Z = 4.2f;
const float TRICE_START_X = -5.0f, TRICE_Z = 8.0f;
const float QUETZ_START_X = 18.0f, QUETZ_START_Y = 9.0f;
const float TREX_START_X = -18.0f, TREX_Z = 0.0f;
const float TREE_HELD_ANGLE = 30.0f;
const float STORE_X = 0.0f, STORE_Z = 0.0f;
const float TRICE8_X = 8.0f, TRICE8_Z = 8.5f;
const float TREX8_X = -9.0f, TREX8_Z = 8.5f;
const float NEST_CX = 12.0f, NEST_CZ = 0.0f;

float scene7Time = 0.0f, scene8Time = 0.0f;
bool scene5Initialized = false;

// Global animation angles
float stepAngle = 0.0f, wingAngle = 0.0f, cloudMove = 0.0f;

// Texture
GLuint groundTex;

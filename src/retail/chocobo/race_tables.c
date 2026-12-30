#include <libetc.h>
#include "chocobo_retail.h"

// Where the parameters of a model command are built.
u8* g_ChocoboLightParams = (u8*)getScratchAddr(0);
// The model file of the course. The packets of the models follow it in RAM.
FieldModelData* g_ChocoboModelData = (FieldModelData*)CHOCOBO_MODEL_ADDRESS;
// Signed amounts that are added to the colours of a model: positive tints it, negative darkens it.
// These are for the birds by their number.
ChocoboLight g_ChocoboMountLight[NUM_CHOCOBO] = {
    {0, 80, 0}, {0, 0, 80}, {80, 20, 40}, {80, -40, -40}, {40, -40, 80}, {80, 80, 80},
};
// The bird of the player by its colour, in the packets of the first and of the second buffer. Only gold differs: it
// glitters.
ChocoboLight g_ChocoboPlayerLight[NUM_CHOCOBO_COLORS] = {
    {80, 80, 0}, // Yellow
    {0, 80, 0}, // Green
    {0, 80, 80}, // Blue
    {-80, -80, -80}, // Black
    {99, 47, -117}, // Gold
};
ChocoboLight g_ChocoboPlayerLightAlt[NUM_CHOCOBO_COLORS] = {
    {80, 80, 0}, // Yellow
    {0, 80, 0}, // Green
    {0, 80, 80}, // Blue
    {-80, -80, -80}, // Black
    {51, 9, -27}, // Gold
};

// Upright textured rectangle without a primitive code; ChocoboInit sets the code, the palette and the page.
#define HUD_RECT(left, top, right, bottom, u, v, uRight, vBottom)                                                      \
    {0, 0x80, 0x80, 0x80, 0, left, top, u, v, 0, right, top, uRight, v, 0,                                             \
     left, bottom, u, vBottom, 0, right, bottom, uRight, vBottom, 0}

// The map of the course.
POLY_FT4 g_ChocoboCourseMapTemplate = HUD_RECT(252, 24, 316, 56, 0, 0, 64, 32);
// The frame of the stamina gauge.
POLY_FT4 g_ChocoboGaugeFrameTemplate = HUD_RECT(20, 120, 36, 216, 236, 159, 251, 255);

// The speeds of the rivals: dash, dashRange, run, runRange.
ChocoboClassSpeed g_ChocoboClassSpeeds[NUM_CHOCOBO_CLASSES] = {
    {2500, 500, 1700, 200}, // Class C
    {3000, 600, 2200, 300}, // Class B
    {3500, 700, 3000, 500}, // Class A
    {5000, 800, 4000, 500}, // Class S
};

// No code of any release reads these two, so their types are only what the values suggest: a curve that rises fast to
// 64 and falls slowly to 0, and two small numbers. Their neighbours belong to the racers and to the camera.
s32 g_ChocoboUnusedArc[15] = {27, 48, 59, 63, 64, 64, 62, 59, 53, 50, 45, 40, 33, 20, 0};
s16 g_ChocoboUnusedPair[2] = {0, 10};

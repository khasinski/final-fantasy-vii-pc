//! PSYQ=3.3 CC1=2.6.3
// Tables of the world map: cameras, colors, sprites, models and regions.
#include "world_actor.h"
#include "world_battles.h"
#include "world_camera.h"
#include "world_light.h"
#include "world_model.h"
#include "world_render.h"
#include "world_script.h"
#include "world_sprite.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_terrain.h"

#define NOT_SAVED 9

typedef struct {
    s32 unused[2];
    s32 column;
    s32 row;
    char* names[5];
} WorldDebugText;

s32 g_WorldScreenDistance = 400;
// Never used
WorldDebugText g_WorldDebugText = {{0, 0}, 12, 34, {"SCR-H", "FROM ", "JUMP ", "OLD  ", "NEW  "}};
// A bit for each terrain on which a chocobo of the kind can walk
s32 g_WorldChocoboTerrains[] = {0x321B6F83, 0x321B6F87, 0x321B6FF3, 0x325B7FF7, 0x375B7FFF};
// For each view of the camera
s32 g_WorldCameraPitches[] = {1500, 1800, 1800, 1800};
s32 g_WorldCameraDistances[] = {10000, 7000, 7000, 4000};
SPRT g_WorldWaitSprites[] = {
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 148, 112, 0, 0, getClut(0, 499), 24, 16},
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 148, 112, 0, 0, getClut(0, 499), 24, 16},
};
u8 g_WorldMapColumns[] = {9, 9, 3, 2}; // in blocks, for each map
u8 g_WorldMapRows[] = {7, 7, 4, 2};
// A bit for each part of the ground a model stands on
u8 g_WorldModelShapes[NUM_COLLIDING_MODELS][8] = {
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x18, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x18, 0x00},
    {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x18, 0x00, 0x00}, {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x18, 0x00, 0x00},
    {0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18}, {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},
    {0x3C, 0x7E, 0xFF, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C}, {0x3C, 0x7E, 0xFF, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x18, 0x3C, 0x7E, 0x7E, 0x3C, 0x18, 0x00},
    {0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x7E, 0x3C, 0x18}, {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x18, 0x18, 0x00, 0x00, 0x00}, {0x00, 0x00, 0x18, 0x3C, 0x3C, 0x18, 0x00, 0x00},
};
// Place of each model in the saved game. Some share one: the model is saved with the position
u8 g_WorldSavedSlots[NUM_MAP_MODELS] = {
    0,         0,         0,         3,         1,         2,         3,         NOT_SAVED, NOT_SAVED, NOT_SAVED,
    5,         5,         NOT_SAVED, 4,         NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, 2,
    NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED, NOT_SAVED,
#ifdef RETAIL_JP
    NOT_SAVED,
#else
    5,
#endif
    NOT_SAVED, NOT_SAVED,
};
CVECTOR g_WorldSkyTop = {0x00, 0x00, 0xFF, 0x00};
CVECTOR g_WorldSkyBottom = {0xFA, 0xFF, 0xFF, 0x00};
POLY_G4 g_WorldSky[] = {
    {PACKET_TAG(0), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 320, 0, 0, 0, 0, 0, 0, 180, 0, 0, 0, 0, 320, 180},
    {PACKET_TAG(0), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 320, 0, 0, 0, 0, 0, 0, 180, 0, 0, 0, 0, 320, 180},
};
POLY_FT4 g_WorldMeteor[] = {
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 0, 0, 0, 180, getClut(240, 491), 0, 0, 143,
     180, 0x0, 0, 0, 0, 243, 0x0, 0, 0, 143, 243, 0x0},
    {PACKET_TAG(0), 0x80, 0x80, 0x80, 0x00, 0, 0, 0, 180, getClut(240, 491), 0, 0, 143,
     180, 0x0, 0, 0, 0, 243, 0x0, 0, 0, 143, 243, 0x0},
};
MATRIX g_WorldLight = {{{-4096, -4096, -4096}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
MATRIX g_WorldUnderwaterLight = {{{0, -4096, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
MATRIX g_WorldLightColor = {{{1774, 0, 0}, {1774, 0, 0}, {1774, 0, 0}}, {0, 0, 0}};
// How the palettes fade into the fog under water: each color is scaled, then the offset is added to the blue
s32 g_WorldPaletteOffsets[] = {0, 32, 48, 64, 80, 88, 96, 100, 104, 108, 112, 116, 120, 124, 126, 127};
s32 g_WorldPaletteScales[] = {128, 96, 80, 64, 48, 40, 32, 28, 24, 20, 16, 12, 8, 4, 2, 1};
WorldBridge g_WorldBridges[] = {
    {5220, 4250, 400, 0, {92, 91, 96, 95, 94, 93, 86, 85, 89, 90, 87, 88}},
    {4011, 3005, 1000, 0, {100, 99, 103, 104, 102, 101, 94, 93, 97, 98, 95, 96}},
    {3731, 3742, 100, 0, {102, 101, 104, 103, 97, 98, 96, 95, 99, 100, 105, 106}},
};
// First frame, then whether the sprite lies on the ground
WorldSpriteKind g_WorldSpriteKinds[] = {
    {0, 1},   {5, 1},   {10, 1},  {11, 1},  {12, 1},  {13, 0},  {16, 0},  {19, 1},  {25, 0},  {30, 1},
    {34, 0},  {39, 1},  {42, 1},  {45, 0},  {49, 0},  {53, 0},  {56, 0},  {60, 0},  {64, 1},  {20, 0},
    {68, 0},  {74, 0},  {78, 0},  {79, 0},  {82, 1},  {86, 1},  {90, 1},  {94, 1},  {98, 1},  {99, 1},
    {100, 1}, {101, 1}, {102, 1}, {103, 1}, {104, 1}, {105, 1}, {106, 0}, {107, 0}, {108, 0}, {109, 0},
    {110, 0}, {111, 0}, {112, 0}, {113, 0}, {114, 0}, {115, 1}, {116, 1}, {117, 1}, {118, 1}, {119, 0},
    {123, 0}, {124, 0}, {125, 0}, {126, 0}, {127, 0}, {128, 0}, {129, 0}, {132, 0}, {136, 0},
};
WorldSpriteFrame g_WorldSpriteFrames[] = {
    {FRAME_FIRST | 1, 1, 32, 32, 0, 32, 15, 47, getClut(48, 500)},
    {1, 1, 32, 32, 16, 32, 31, 47, getClut(48, 500)},
    {1, 1, 32, 32, 32, 32, 47, 47, getClut(48, 500)},
    {2, 1, 32, 32, 48, 32, 63, 47, getClut(48, 500)},
    {2, 1, 32, 32, 64, 32, 79, 47, getClut(48, 500)},
    {FRAME_FIRST | 1, 1, 32, 32, 15, 32, 0, 47, getClut(48, 500)},
    {1, 1, 32, 32, 31, 32, 16, 47, getClut(48, 500)},
    {1, 1, 32, 32, 47, 32, 32, 47, getClut(48, 500)},
    {2, 1, 32, 32, 63, 32, 48, 47, getClut(48, 500)},
    {2, 1, 32, 32, 79, 32, 64, 47, getClut(48, 500)},
    {FRAME_FIRST | 127, 2, 8, 8, 56, 0, 63, 15, getClut(16, 500)},
    {FRAME_FIRST | 127, 2, 8, 8, 48, 0, 55, 15, getClut(16, 500)},
    {FRAME_FIRST | 127, 2, 16, 16, 0, 0, 15, 15, getClut(0, 500)},
    {FRAME_FIRST | 1, 1, 32, 32, 0, 48, 15, 63, getClut(64, 500)},
    {1, 1, 32, 32, 16, 48, 31, 63, getClut(64, 500)},
    {1, 1, 32, 32, 32, 48, 47, 63, getClut(64, 500)},
    {FRAME_FIRST | 2, 1, 32, 32, 0, 16, 15, 31, getClut(32, 500)},
    {2, 1, 32, 32, 16, 16, 31, 31, getClut(32, 500)},
    {3, 1, 32, 32, 32, 16, 47, 31, getClut(32, 500)},
    {FRAME_FIRST | 10, FRAME_GROW | 1, 0, 0, 192, 0, 255, 63, getClut(16, 501)},
    {FRAME_FIRST | 3, 0, 32, 32, 128, 128, 159, 159, getClut(64, 501)},
    {3, 0, 32, 32, 160, 128, 191, 159, getClut(64, 501)},
    {3, 0, 32, 32, 128, 160, 159, 191, getClut(64, 501)},
    {3, 0, 32, 32, 160, 160, 191, 191, getClut(64, 501)},
    {3, 0, 32, 32, 160, 192, 191, 223, getClut(64, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 0, 64, 7, 71, getClut(80, 500)},
    {1, 1, 16, 16, 8, 64, 15, 71, getClut(80, 500)},
    {1, 1, 16, 16, 16, 64, 23, 71, getClut(80, 500)},
    {2, 1, 16, 16, 24, 64, 31, 71, getClut(80, 500)},
    {2, 1, 16, 16, 32, 64, 39, 71, getClut(80, 500)},
    {FRAME_FIRST | 1, 0, 32, 32, 0, 88, 15, 103, getClut(112, 500)},
    {1, 0, 32, 32, 16, 88, 31, 103, getClut(112, 500)},
    {2, 0, 32, 32, 32, 88, 47, 103, getClut(112, 500)},
    {2, 0, 32, 32, 48, 88, 63, 103, getClut(112, 500)},
    {FRAME_FIRST | 1, 0, 24, 24, 0, 104, 15, 119, getClut(128, 500)},
    {1, 0, 24, 24, 16, 104, 31, 127, getClut(128, 500)},
    {2, 0, 24, 24, 32, 104, 47, 119, getClut(128, 500)},
    {2, 0, 24, 24, 48, 104, 63, 119, getClut(128, 500)},
    {2, 0, 24, 24, 64, 104, 79, 119, getClut(128, 500)},
    {FRAME_FIRST | 2, 0, 32, 32, 0, 144, 23, 167, getClut(144, 500)},
    {3, 0, 32, 32, 24, 144, 47, 167, getClut(144, 500)},
    {4, 0, 32, 32, 48, 144, 71, 167, getClut(144, 500)},
    {FRAME_FIRST | 2, 0, 24, 24, 0, 128, 15, 143, getClut(144, 500)},
    {2, 0, 24, 24, 16, 128, 31, 143, getClut(144, 500)},
    {2, 0, 24, 24, 32, 128, 47, 143, getClut(144, 500)},
    {FRAME_FIRST | 2, 0, 32, 32, 0, 168, 23, 199, getClut(160, 500)},
    {2, 0, 32, 32, 24, 168, 47, 199, getClut(160, 500)},
    {2, 0, 32, 32, 48, 168, 71, 199, getClut(160, 500)},
    {2, 0, 32, 32, 72, 168, 95, 199, getClut(160, 500)},
    {FRAME_FIRST | 2, 0, 48, 48, 0, 200, 23, 223, getClut(192, 500)},
    {2, 0, 48, 48, 24, 200, 47, 223, getClut(192, 500)},
    {2, 0, 48, 48, 48, 200, 71, 223, getClut(192, 500)},
    {2, 0, 48, 48, 72, 200, 95, 223, getClut(192, 500)},
    {FRAME_FIRST | 2, 0, 32, 32, 96, 224, 119, 247, getClut(224, 500)},
    {2, 0, 32, 32, 120, 224, 143, 247, getClut(224, 500)},
    {2, 0, 32, 32, 144, 224, 167, 247, getClut(224, 500)},
    {FRAME_FIRST | 2, 0, 32, 32, 0, 224, 23, 247, getClut(208, 500)},
    {2, 0, 32, 32, 24, 224, 47, 247, getClut(208, 500)},
    {2, 0, 32, 32, 48, 224, 71, 247, getClut(208, 500)},
    {2, 0, 32, 32, 72, 224, 95, 247, getClut(208, 500)},
    {FRAME_FIRST | 2, 0, 24, 24, 64, 0, 79, 15, getClut(240, 500)},
    {2, 0, 24, 24, 80, 0, 95, 15, getClut(240, 500)},
    {2, 0, 24, 24, 96, 0, 111, 15, getClut(240, 500)},
    {2, 0, 24, 24, 112, 0, 127, 15, getClut(240, 500)},
    {FRAME_FIRST | 2, 0, 24, 24, 128, 0, 143, 15, getClut(0, 501)},
    {2, 0, 24, 24, 144, 0, 159, 15, getClut(0, 501)},
    {2, 0, 24, 24, 160, 0, 175, 15, getClut(0, 501)},
    {2, 0, 24, 24, 176, 0, 191, 15, getClut(0, 501)},
    {FRAME_FIRST | 1, 0, 32, 32, 48, 16, 63, 31, getClut(32, 501)},
    {1, 0, 32, 32, 64, 16, 79, 31, getClut(32, 501)},
    {1, 0, 32, 32, 80, 16, 95, 31, getClut(32, 501)},
    {1, 0, 32, 32, 96, 16, 111, 31, getClut(32, 501)},
    {1, 0, 32, 32, 112, 16, 127, 31, getClut(32, 501)},
    {1, 0, 32, 32, 128, 16, 143, 31, getClut(32, 501)},
    {FRAME_FIRST | 1, 0, 32, 32, 144, 16, 159, 31, getClut(32, 501)},
    {1, 0, 32, 32, 160, 16, 175, 31, getClut(32, 501)},
    {1, 0, 32, 32, 176, 16, 191, 31, getClut(32, 501)},
    {1, 0, 32, 32, 160, 16, 175, 31, getClut(32, 501)},
    {FRAME_FIRST | 1, 0, 32, 32, 144, 16, 159, 31, getClut(32, 501)},
    {FRAME_FIRST | 3, 0, 32, 32, 80, 32, 95, 47, getClut(32, 501)},
    {3, 0, 32, 32, 96, 32, 111, 47, getClut(32, 501)},
    {3, 0, 32, 32, 112, 32, 127, 47, getClut(32, 501)},
    {FRAME_FIRST | 5, 0, 128, 128, 192, 64, 224, 96, getClut(48, 501)},
    {5, 0, 128, 128, 192, 128, 224, 160, getClut(48, 501)},
    {5, 0, 128, 128, 192, 192, 224, 224, getClut(48, 501)},
    {5, 0, 128, 128, 128, 64, 160, 96, getClut(48, 501)},
    {FRAME_FIRST | 5, 0, 128, 128, 224, 64, 255, 96, getClut(48, 501)},
    {5, 0, 128, 128, 224, 128, 255, 160, getClut(48, 501)},
    {5, 0, 128, 128, 224, 192, 255, 224, getClut(48, 501)},
    {5, 0, 128, 128, 160, 64, 191, 96, getClut(48, 501)},
    {FRAME_FIRST | 5, 0, 128, 128, 192, 96, 224, 127, getClut(48, 501)},
    {5, 0, 128, 128, 192, 160, 224, 191, getClut(48, 501)},
    {5, 0, 128, 128, 192, 224, 224, 255, getClut(48, 501)},
    {5, 0, 128, 128, 128, 96, 160, 127, getClut(48, 501)},
    {FRAME_FIRST | 5, 0, 128, 128, 224, 96, 255, 127, getClut(48, 501)},
    {5, 0, 128, 128, 224, 160, 255, 191, getClut(48, 501)},
    {5, 0, 128, 128, 224, 224, 255, 255, getClut(48, 501)},
    {5, 0, 128, 128, 160, 96, 191, 127, getClut(48, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 32, 64, 128, 87, 143, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 64, 95, 144, 72, 167, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 32, 64, 63, 64, 48, 87, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 64, 95, 167, 72, 144, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 32, 64, 143, 87, 128, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 64, 72, 167, 95, 144, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 32, 64, 48, 64, 63, 87, getClut(112, 501)},
    {FRAME_FIRST | 30, FRAME_LIGHT_UP | 1, 64, 64, 72, 144, 95, 167, getClut(112, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 48, 48, 63, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 64, 48, 79, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 80, 48, 95, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 63, 48, 48, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 79, 48, 64, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 95, 48, 80, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 96, 48, 111, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 112, 48, 127, 63, getClut(128, 501)},
    {FRAME_FIRST | 1, 1, 16, 16, 128, 48, 143, 63, getClut(128, 501)},
    {FRAME_FIRST | 2, 0, 24, 24, 128, 32, 143, 47, getClut(144, 501)},
    {FRAME_FIRST | 2, 0, 24, 24, 144, 32, 159, 47, getClut(144, 501)},
    {FRAME_FIRST | 2, 0, 24, 24, 160, 32, 175, 47, getClut(144, 501)},
    {FRAME_FIRST | 2, 0, 24, 24, 176, 32, 191, 47, getClut(144, 501)},
    {FRAME_FIRST | 4, 0, 48, 48, 64, 64, 87, 87, getClut(160, 501)},
    {4, 0, 48, 48, 88, 64, 111, 87, getClut(160, 501)},
    {4, FRAME_FADE, 48, 64, 112, 64, 143, 95, getClut(160, 501)},
    {4, FRAME_FADE, 48, 64, 144, 64, 175, 95, getClut(160, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 144, 48, 159, 63, getClut(176, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 160, 48, 175, 63, getClut(176, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 176, 48, 191, 63, getClut(176, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 175, 48, 160, 63, getClut(176, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 159, 48, 144, 63, getClut(176, 501)},
    {FRAME_FIRST | 1, 2, 20, 20, 176, 64, 191, 79, getClut(176, 501)},
    {FRAME_FIRST | 20, 1, 48, 48, 192, 64, 223, 95, getClut(192, 501)},
    {20, 1, 48, 48, 224, 64, 255, 95, getClut(192, 501)},
    {40, FRAME_FADE_FAST | 1, 48, 48, 192, 96, 223, 127, getClut(192, 501)},
    {FRAME_FIRST | 1, FRAME_REPEAT | 1, 16, 16, 112, 96, 143, 127, getClut(208, 501)},
    {1, FRAME_REPEAT | 1, 16, 16, 144, 96, 175, 127, getClut(208, 501)},
    {1, FRAME_REPEAT | 1, 16, 16, 112, 128, 143, 159, getClut(208, 501)},
    {1, FRAME_REPEAT | 1, 16, 16, 144, 128, 175, 159, getClut(208, 501)},
    {FRAME_FIRST | 2, FRAME_REPEAT | 1, 32, 32, 224, 224, 255, 255, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 192, 224, 223, 255, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 224, 192, 255, 223, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 192, 192, 223, 223, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 224, 160, 255, 191, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 192, 160, 223, 191, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 224, 128, 255, 159, getClut(224, 501)},
    {2, FRAME_REPEAT | 1, 32, 32, 192, 128, 223, 159, getClut(224, 501)},
    {FRAME_FIRST | 0, 0, 0, 0, 0, 0, 0, 0, 0x0},
};
// Colors which are added to those of the models: for five kinds of chocobos, then for two of the submarine
SVECTOR g_WorldModelColors[] = {
    {50, 50, -30, 0},  {-30, 50, -30, 0},  {-30, 50, 50, 0},  {-80, -80, -80, 0},
    {69, 17, -147, 0}, {0, -255, -255, 0}, {-17, -15, 10, 0},
};
// Number of each model among those in the memory, from 1; -1 is not there. The leaders (0) have files of their own.
// A line for each set (g_WorldModelSet)
s8 g_WorldModelNumbers[][NUM_MAP_MODELS] = {
    {0, 0,  0,  -1, 1,  2,  3,  9,  -1, -1, -1, -1, 5,  -1, 8,  6,
     7, -1, -1, -1, -1, -1, -1, -1, 4,  10, -1, -1, -1, -1, -1, -1},
    {0, 0,  0,  3, 1,  -1, -1, 9,  -1, 10, 12, -1, 5,  4,  8,  6,
     7, -1, -1, 2, -1, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, 12, -1, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
    {0, 0,  0,  3, 1,  -1, -1, 9,  -1, 10, 12, -1, 5,  4,  8,  6,
     7, -1, -1, 2, -1, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, 12, -1, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#ifdef RETAIL_JP
    {0, 0,  0,  3, 1,  -1, -1, 9,  -1, 10, -1, 12, 5,  4,  8,  6,
     7, -1, -1, 2, -1, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#else
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, -1, 12, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#endif
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, -1, 12, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#ifdef RETAIL_JP
    {0, 0,  0,  3, 1,  -1, -1, 9,  -1, 10, -1, 12, 5,  4,  8,  6,
     7, -1, -1, 2, -1, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#else
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, -1, -1, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, -1, 12, -1, -1, -1, 11, -1, -1},
#endif
#ifdef RETAIL_JP
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, -1, 12, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, 11, 13, -1, -1, -1, -1, -1, -1},
#else
    {0, 0,  0,  3, 1, -1, -1, -1, -1, 10, -1, -1, 5,  4,  8,  6,
     7, -1, -1, 2, 9, -1, -1, -1, -1, 12, -1, -1, -1, 11, -1, -1},
#endif
    {0,  0,  0,  -1, -1, -1, -1, 2,  1,  -1, -1, -1, -1, -1, -1, -1,
     -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
    {0,  0,  0,  -1, -1, -1, -1, 2,  1,  -1, -1, -1, -1, -1, -1, -1,
     -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1},
#ifdef RETAIL_JP
    {0,  0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 1,  -1, -1,
     -1, 2, 3, -1, -1, -1, -1, -1, -1, -1, 4,  5,  6,  -1, -1, -1},
#else
    {0,  0, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 1,  -1, -1,
     -1, 2, 3, -1, -1, -1, -1, -1, -1, -1, 4,  5,  6,  -1, 7,  -1},
#endif
    {0,  0,  0,  -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
     -1, -1, -1, -1, -1, 1,  2,  3,  -1, -1, -1, -1, -1, -1, -1, -1},
};
// The terrains to which the four lists of battles of a region belong. Where the grass comes again, the list is not used
u8 g_WorldBattleTerrains[][NUM_REGION_TERRAINS] = {
    {TERRAIN_GRASS, 9, TERRAIN_GRASS, 17},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_GRASS, 17},
    {TERRAIN_GRASS, 9, TERRAIN_FOREST, 17},
    {TERRAIN_GRASS, 20, TERRAIN_GRASS, 17},
    {TERRAIN_GRASS, 9, TERRAIN_DESERT, 17},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_JUNGLE, 17},
    {TERRAIN_GRASS, 9, 19, 17},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_FOREST, 17},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_FOREST, 17},
    {TERRAIN_GRASS, 9, TERRAIN_ROPE_BRIDGE, 17},
    {TERRAIN_GRASS, 9, TERRAIN_JUNGLE, 17},
    {TERRAIN_GRASS, TERRAIN_SNOW, 9, 17},
    {TERRAIN_GRASS, 9, TERRAIN_JUNGLE, 17},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_DESERT, TERRAIN_RIVERSIDE},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_DESERT, TERRAIN_GRASS},
    {TERRAIN_GRASS, TERRAIN_GRASS, TERRAIN_FOREST, TERRAIN_GRASS},
};
// Out of 256 battles in the forests and jungles of a region, how many are with Yuffie
u8 g_WorldYuffieChances[] = {
#ifdef RETAIL_JP
    0, 0, 16, 0, 0, 16, 0, 64, 32, 0, 32, 0, 32, 0, 0, 32,
#else
    0, 0, 32, 0, 0, 64, 0, 64, 255, 0, 128, 0, 128, 0, 0, 128,
#endif
};

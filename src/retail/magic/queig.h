#ifndef MAGIC_QUEIG_H
#define MAGIC_QUEIG_H

#include "effect.h"
#include "shards.h"

#define ROCK_RADIUS 1450
#define GROW_FRAMES 12 // of the rock

// Quake3: rays circle the targets, and a rock rises out of the ground and falls to pieces.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 step;   // of the task that starts the others: rays started so far
    s16 angle;  // of a ray: how far it has circled
    s16 turn;   // of a ray: where it starts
    s16 radius; // of a ray: its scale; of a puff of dust: where its picture is
    s16 growth; // of the rock and the wave: of the radius; of a ray: which model it uses; of a puff: its size
    s16 height; // of a puff: its speed, negative is upwards; of the rock: how far its shape has changed
    s16 rise;   // of a ray: change of its width; of a puff: of its speed; of the rock: of `height`
    s16 pad1A;
    s16 flash; // flashes started so far
    s16 pad1E;
} HOST_SLOT MagicQuake3Effect;

#define ROCK_VERTICES 97

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot; // for MagicBreakRock the vertices of the shape that breaks up
    s32 otLen;
    void* prim;
    u32 tpage; // in the upper half
    s32 opz;   // for MagicBreakRock: sets how long the rock takes to come apart
    s32 speed; // of the lowest pieces, before a random factor; the higher ones are faster
    s32 otz;
    s32 pad20;
    s32 faces; // looked at so far
    s32 life;  // of a piece, before it fades
    MATRIX view;
    MATRIX matrix; // of the piece
    u8 pad6C[0x10];
    VECTOR offset; // not used, the one of queir.h is
    VECTOR scale;
    u8 pad9C[0x10];
    SVECTOR pos; // of the rock
    SVECTOR vertices[4];
    SVECTOR middle;
} RockWork;

#define ROCK_WORK ((RockWork*)PSX_SCRATCHPAD(0x000))

extern MagicQuake3Effect g_BattleEffectSlots[];
MagicShard g_MagicShards[6591];
extern s32 g_MagicRockModel[];
extern SVECTOR g_MagicRockStart[ROCK_VERTICES];
extern SVECTOR g_MagicRockEnd[ROCK_VERTICES];
SVECTOR g_MagicRockChange[ROCK_VERTICES];
s32 g_MagicTargets;

void MagicBreakRock(RockWork* work);
void* MagicAddShards(RockWork* work, s32 frame);
void MagicDrawWave(void);
void MagicDrawDust(void);
void MagicSetRockShape(SVECTOR* shape);
void MagicSetRockChange(SVECTOR* from, SVECTOR* to, SVECTOR* change);
void MagicDrawRockAll(void);
void MagicDrawRock(void);

// Models, sprites and animation frames
extern s32* g_MagicRayModels[4];

// Scene state and timing
extern s16 g_MagicRayFramesAll[12];
extern s16 g_MagicRayAnglesAll[12];
extern s16 g_MagicRaySizesAll[12];
s16 g_MagicFlashFrames[7];
extern s16 g_MagicFlashX[7];
extern s16 g_MagicFlashZ[7];
extern s16 g_MagicRayFrames[8];
extern s16 g_MagicRayAngles[8];
extern s16 g_MagicRaySizes[8];

#endif

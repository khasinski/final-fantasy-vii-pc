#ifndef RETAIL_MAGIC_IFLEET_H
#define RETAIL_MAGIC_IFLEET_H

#include "effect.h"

#define FLAME_FRAMES 9

// Every task except the shock waves and flames below: the parts of the scene, a spark, a puff of fire, a ring.
typedef struct {
    s16 startFrame;
    s16 frame; // of a spark: how many are left
    SVECTOR pos;
    SVECTOR velocity; // of a ring: its rotation
    s16 scale;
    s16 pad16[5];
} HOST_SLOT IfleetEffect;

// A shock wave or a flame of the ground.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 width;  // of a shock wave: X/Y radius scale
    s16 height; // of a shock wave: Z depth scale
    s16 pad10[8];
} HOST_SLOT IfleetScaledEffect;

extern IfleetEffect g_BattleEffectSlots[];
MATRIX g_MagicPlace;
MATRIX g_MagicView;
extern ModelRenderDesc g_MagicPillarModel;
extern MATRIX g_MagicPillarMat;
extern ModelRenderDesc g_MagicShockModel;
extern MATRIX g_MagicShockMat;
extern MATRIX g_MagicFlameMat;
extern SpriteRenderDesc g_MagicFlameDesc;
extern SpriteAnim* g_MagicFlameAnims[FLAME_FRAMES];
extern ModelRenderDesc g_MagicRingModel;
extern MatrixScaleWork* g_MagicRingWork;
extern u32 g_MagicHeatTexture[1];

// Positions and transforms
extern SVECTOR* g_MagicGroundBurstSteps; // how far each vertex moves in a frame
extern MATRIX g_MagicGroundBurstMat;
extern SVECTOR g_MagicShellAngles;
extern MATRIX g_MagicChargeMat;
extern SVECTOR g_MagicIfritPos;
extern SVECTOR g_MagicFireballAngles;
extern VECTOR g_MagicFireballScale;
extern MATRIX g_MagicFireballMat;
extern MATRIX* g_MagicFireballView;
extern SVECTOR g_MagicPlaceAngle;
extern SVECTOR* g_MagicBreathWork;
SVECTOR g_MagicMouthOffset;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicGroundBurst;
extern ModelRenderDesc g_MagicGroundBurstShadow;
extern ModelRenderDesc g_MagicShell;
extern ModelRenderDesc g_MagicCharge;
extern ModelRenderDesc g_MagicFireball;
extern SpriteRenderDesc g_MagicBreath;

// Drawing buffers and scratchpad pointers
extern POLY_FT4* g_MagicStripBuffer; // two pages of STRIP_COUNT
extern RECT g_MagicHeatTextureRect;
POLY_FT4* g_MagicStrip;
POLY_FT4 g_MagicHeatVeil[2]; // adds black: only sets the transparency bit in the picture, for the copy
extern RotTransWork* g_MagicFlightWork;
extern PlaceWork* g_MagicMouthWork;

// Camera scripts
extern s16 g_MagicCameraScript1[];
extern s16 g_MagicCameraScript2[];

// Scene state and timing
s32 g_MagicTargets;

#endif

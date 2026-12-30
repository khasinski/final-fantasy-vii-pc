#ifndef MAGIC_ANGERMAX_H
#define MAGIC_ANGERMAX_H

#include "effect.h"
#include "attack_target.h"
#include "work_types.h"

// Angermax: the gun arm flashes for each of the hits, and sparks fly off the targets.
typedef struct {
    s16 startFrame; // of the sequence of hits: the index of the next one; of the light on the ground: dim
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    CVECTOR color;
    s16 depthBias;
    s16 pad1A[3];
} HOST_SLOT MagicAngermaxEffect;

// Scratchpad work area
typedef struct {
    SVECTOR pos;
    SVECTOR vector;
    MATRIX matrix;
} MagicHitWork;

extern MagicAngermaxEffect g_BattleEffectSlots[];
extern MagicHitWork* g_MagicHitWork;
extern VectorWork* g_MagicFloorWork;
s32 g_MagicTargets;
SpriteAnim g_MagicExplosionFrames;

void MagicDrawSpark(void);
void MagicUpdateHits(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicHit;
extern SpriteRenderDesc g_MagicExplosion;
extern ModelRenderDesc g_MagicMuzzle;
extern ModelRenderDesc g_MagicMuzzleTip;

// Drawing buffers and scratchpad pointers
extern ProjectWork* g_MagicProjectWork;

// Positions and transforms
extern SVECTOR g_MagicFloorCorner0;
extern SVECTOR g_MagicFloorCorner1;
extern SVECTOR g_MagicFloorCorner2;
extern SVECTOR g_MagicFloorCorner3;
extern MATRIX g_MagicFloorMatrix;
extern SVECTOR g_MagicFloorRotation;
extern SVECTOR g_MagicTipOffset;
extern MATRIX g_MagicMuzzleMatrix;
extern MATRIX g_MagicMuzzleTipMatrix;
extern MATRIX* g_MagicMuzzleWork;

// Scene state and timing
s32 g_MagicTarget;
extern s16 g_MagicHitFrames[];

#endif

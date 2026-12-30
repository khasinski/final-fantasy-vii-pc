#ifndef RETAIL_MAGIC_ATOMIC_H
#define RETAIL_MAGIC_ATOMIC_H

#include "effect.h"

#define LARGE_BURST 4 // the kind that is drawn twice as large

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;      // of the attack: where the caster is; nothing reads it
    SVECTOR velocity; // of the attack: where the target is; of a bolt or orb: its rotation; of the ball: its speed
    s16 angle;        // of an orb: on its circle
    s16 kind;
    s16 scale; // of the bolt: its length; of an orb: its size
    s16 pad1A;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicAtomicEffect;

extern MagicAtomicEffect g_BattleEffectSlots[];
MATRIX g_MagicDirection;

void MagicDrawBurst(void);
void MagicDrawBolt(void);
void MagicDrawOrb(void);
void MagicDrawLight(void);
void MagicDrawBlast(void);
void MagicDrawLightning(void);
void MagicDrawPillar(void);
void MagicDrawBall(void);
void MagicDrawFloor(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicBlast;
extern s32 g_MagicBlastModel[];
extern s32 g_MagicBlastRingModel[];
extern s32 g_MagicBlastDiscModel[];
extern SpriteRenderDesc g_MagicBlastLight;
extern SpriteRenderDesc g_MagicLightning;
SpriteAnim* g_MagicLightningFrames[2];
extern ModelRenderDesc g_MagicPillar;
extern ModelRenderDesc g_MagicBallShell;
extern s32* g_MagicBallShellModels[5];
extern ModelRenderDesc g_MagicBall;
extern s32 g_MagicBallModel[];
extern s32 g_MagicBallCoreModel[];
extern s32 g_MagicBallStarModel[];
extern ModelRenderDesc g_MagicFloor;

// Scene state and timing
s32 g_MagicBlastLevel;
extern s16 g_MagicBallLevel;
extern s16 g_MagicBallStep;
extern s16 g_MagicBallShellOrder[];
extern s16 g_MagicFloorLevel;

// Positions and transforms
VECTOR g_MagicBlastScale;
VECTOR g_MagicPillarScale;
VECTOR g_MagicBallScale;
extern VECTOR g_MagicBallStarScale;
VECTOR g_MagicFloorScale;
extern MATRIX g_MagicIdentity;

#endif

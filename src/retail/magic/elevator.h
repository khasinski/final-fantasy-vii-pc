#ifndef MAGIC_ELEVATOR_H
#define MAGIC_ELEVATOR_H

#include "effect.h"

// A volley sweeps the glass lift: a shot that hits breaks the round wall where it enters and where it leaves, and
// splinters fall from both holes.
#define SPLINTER_COUNT 600
#define VOLLEY_FRAMES 45

typedef struct {
    s16 life; // 0: free
    s16 pad2;
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR angles;
    SVECTOR spin;
} MagicSplinter;

extern SVECTOR g_MagicLiftCenter;
MagicSplinter g_MagicSplinters[SPLINTER_COUNT];
SVECTOR g_MagicGunPos;
s32 g_MagicWallDistance; // from the middle to the gun, squared, less the squared radius of the lift, >> 12
s32 g_MagicGunX;         // the gun from the middle of the lift
s32 g_MagicGunZ;

void MagicUpdateSplinters(void);
void MagicUpdateVolley(void);

// Positions and transforms
extern SVECTOR g_MagicSplinterShape[3];
SVECTOR g_MagicOrigin;
extern SVECTOR g_MagicSplinterAngles;
extern VECTOR g_MagicSplinterScale;
SVECTOR g_MagicEntry;
SVECTOR g_MagicExit;
SVECTOR g_MagicShot;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicFlash;

// Scene state and timing
s32 g_MagicGlassBroken;
s32 g_MagicMissed;    // what MagicFindHoles returned
s32 g_MagicShotSlope; // twice the way along the shot from the middle of the lift to the gun

#endif

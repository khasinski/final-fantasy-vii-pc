#ifndef RETAIL_MAGIC_BACUME_H
#define RETAIL_MAGIC_BACUME_H

#include "effect.h"

#define TRAIL_COUNT 200
#define SUCTION_RADIUS 3000   // where the light comes from: around the axis of the path
#define SUCTION_DISTANCE 5000 // and along it, seen from the caster
#define FLIGHT_FRAMES 10
#define FLIGHT_SPEED 300

// The path from the caster to the target, its mouth, or something that the mouth draws in.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR offset; // from the caster, before the rotation; of the path: where the target is
    SVECTOR rotation;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicSuctionEffect;

extern MagicSuctionEffect g_BattleEffectSlots[];
MagicTrailPiece g_MagicTrails[TRAIL_COUNT];

s32 MagicDrawTrails(void);
MagicTrailPiece* MagicAddTrail(void);
void MagicDrawSpark(void);
void MagicUpdateStreak(void);
void MagicDrawMouth(void);

#endif

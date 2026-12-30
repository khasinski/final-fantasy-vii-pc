#ifndef RETAIL_MAGIC_LASER2_H
#define RETAIL_MAGIC_LASER2_H

#include "effect.h"

#define TRAIL_COUNT 500 // pieces of all trails
#define TRAIL_FRAMES 8  // that a piece is seen
#define TRAIL_HALF_HEIGHT 20
#define BEAM_COUNT 10
#define BEAM_FRAMES 16
#define FLIGHT_FRAMES 10 // to the target, then a beam winds around it
#define ATTACK_FRAMES 30

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is; of the muzzle flash: its rotation
    s16 angle;
    s16 angleSpeed;
    s16 radius;
    s16 maxRadius;
    s16 target;
    s16 pad1E;
} HOST_SLOT Laser2BeamEffect;

extern Laser2BeamEffect g_BattleEffectSlots[];
extern s16 g_MagicLaserDir; // -1 when the target is on the side of the smaller z
MagicTrailPiece g_MagicTrails[TRAIL_COUNT];
extern u32 g_MagicTimData[];

void MagicDrawMuzzle(void);

#endif

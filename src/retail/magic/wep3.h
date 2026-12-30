#ifndef RETAIL_MAGIC_WEP3_H
#define RETAIL_MAGIC_WEP3_H

#include "effect.h"
#include "attack_target.h"

#define TRAIL_CAPACITY 10
#include "trail.h"

#define TRAIL_COUNT 8
#define ORB_SIZE 0xC80 // of the picture at the oldest point of the trail
#define ORB_FLIGHT_FRAMES 8
#define RAY_WIDEN_FRAMES 5

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a sphere, vx and vz: angles, vy: the change of vx in one frame, pad: that of vz
    s16 size;
    s16 growth;
    s16 trail; // of an orb that is drawn
    s16 pad1A;
    s16 delay; // in frames; of MagicUpdateAttack and MagicUpdateOrb: the trail of the next orb
    s16 growFrames;
} HOST_SLOT MagicWeaponEffect;

// A ray has the same entries of g_BattleEffectSlots in another layout.
typedef struct {
    s16 startFrame;
    s16 frame;
    VECTOR direction;
    s16 width;
    s16 widthSpeed;
    s16 length;
    s16 lengthSpeed;
    s16 pad1C[2];
} HOST_SLOT MagicRayEffect;

extern MagicWeaponEffect g_BattleEffectSlots[];
SVECTOR g_MagicTargetPos;
SVECTOR g_MagicCasterPos; // where the attack leaves the caster; pad: the radius of the caster and 0x100
VECTOR g_MagicDirection;
s32 g_MagicTargets;
MagicTrail g_MagicTrails[TRAIL_COUNT];
SVECTOR g_MagicTrailPoints[TRAIL_COUNT][TRAIL_CAPACITY];

void MagicDrawGlow(void);
void MagicDrawBlast(void);
void MagicDrawOrb(void);
void MagicDrawWave(void);
void MagicDrawRay(void);
void MagicDrawSphere(void);
void MagicDrawSpark(void);
void MagicUpdateOrb(void);
void MagicUpdateRays(void);
void MagicUpdateAttack(void);

#endif

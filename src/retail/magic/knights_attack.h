#ifndef RETAIL_MAGIC_KNIGHTS_ATTACK_H
#define RETAIL_MAGIC_KNIGHTS_ATTACK_H

#include "knights.h"

// The attacks of the single knights: each comes in, strikes and leaves; most of them fade in and out.

#define HAND_BONE 30 // of the third and the ninth knight

typedef struct {
    SVECTOR v; // first the angles, then the place
    VECTOR scale;
    MATRIX mat;
} KnightOrbitWork;

extern KnightEffect g_BattleEffectSlots[];
extern SpriteAnim g_MagicEmberFrames;
SpriteAnim g_MagicSparkleFrames;

void MagicStepRamp(void);
void MagicSpawnImpactFromBone(KnightModel* knight);
void MagicSpawnSlashRing(KnightRingDesc* desc, SVECTOR* pos);
void MagicDrawArthurFlash(void);
void MagicTriggerSlashRingA(void);
void MagicDrawSparkle(void);
void MagicDrawSpinSphere(void);
void MagicDrawStarCircle(void);

// Puts the knight on a circle in the plane that the angles in orbit give; scaleY makes an ellipse of it. The work is
// read again after every call.
#define PLACE_ON_ORBIT(knight, orbit, work, angle, radius, scaleY, z)                                                  \
    RotMatrixYXZ((orbit), &(work)->mat);                                                                               \
    (work)->v.vx = (rcos(angle) * (radius)) >> 12;                                                                     \
    (work)->v.vy = (rsin(angle) * (radius)) >> 12;                                                                     \
    (work)->v.vz = 0;                                                                                                  \
    (work)->scale.vx = (work)->scale.vz = 0x1000;                                                                      \
    (work)->scale.vy = (scaleY);                                                                                       \
    ScaleMatrix(&(work)->mat, &(work)->scale);                                                                         \
    ApplyMatrixSV(&(work)->mat, &(work)->v, &(work)->v);                                                               \
    (knight)->pos.vx = (work)->v.vx;                                                                                   \
    (knight)->pos.vy = (work)->v.vy;                                                                                   \
    (knight)->pos.vz = (work)->v.vz + (z)

void MagicDrawKnightSpark(void);

#endif

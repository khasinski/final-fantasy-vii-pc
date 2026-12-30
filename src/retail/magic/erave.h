#ifndef MAGIC_ERAVE_H
#define MAGIC_ERAVE_H

#include "effect.h"

// The caster rushes at one target after another and strikes five times, with more flying off at
// each hit, while the screen is red.
// What flies off a hit is in erave_hit.c.
#define HIT_COUNT 5

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: speed
    union {
        struct {
            VECTOR direction;
            s16 width;
            s16 length;
        } ray;
        struct {
            s16 angle;
            s16 spin;
            s16 size;
            s16 shrink;
        } ring;
        struct {
            s16 padC;
            s16 speedY;
            s32 pad10;
            s16 angleX;
            s16 spinX;
            s16 angleZ;
            s16 spinZ;
            s16 size;
            s16 model;
        } rock;
        struct {
            s32 padC[2];
            s16 footDust;
            s16 sound;
            s16 target; // the unit; of a hit: which one in the row it is
            s16 hit;    // the next one; of a hit: its damage, negative for a miss
            s32 pad1C;
        } attack;
    } u;
} HOST_SLOT MagicEraveEffect;

extern MagicEraveEffect g_BattleEffectSlots[];

void MagicUpdateHit(void);

// Scene state and timing
s32 g_MagicTargets; // set, but not read
s32 g_MagicSource;
extern s32 g_MagicMoveFrames[HIT_COUNT];
s32 g_MagicHitFrames[HIT_COUNT];
extern s32 g_MagicFootDustFrames[];
extern s32 g_MagicSoundFrames[];
extern s32 g_MagicSounds[];

// Positions and transforms
SVECTOR g_MagicSourcePos;
SVECTOR g_MagicNextPos; // pad: the yaw there
SVECTOR g_MagicStep;
SVECTOR g_MagicSavedPos;
SVECTOR g_MagicSavedRotation;

#endif

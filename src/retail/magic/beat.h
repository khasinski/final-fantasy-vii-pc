#ifndef RETAIL_MAGIC_BEAT_H
#define RETAIL_MAGIC_BEAT_H

#include "effect.h"

// A pillar of light fades in at the target, sparks fall, then glints burst out of the target.
typedef struct {
    s16 startFrame; // of the light and the task that spawns the sparks: the target; of a burst: which animation
    s16 frame;
    SVECTOR pos;
    union {
        SVECTOR velocity; // of a glint
        struct {
            s16 pad0;
            s16 angle; // of the spiral, around the target
            s16 roll;  // of a spark
            s16 pad6;
        } turn;
    } u;
    s16 size;
    s16 depth; // how much closer to the camera it is drawn, negative; of the spiral: its radius
    s16 pad18[4];
} HOST_SLOT MagicLightEffect;

extern MagicLightEffect g_BattleEffectSlots[];

void MagicUpdateSounds(void);
void MagicSpawnLight(s32 target, s32 caster);

#endif

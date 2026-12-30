#ifndef RETAIL_MAGIC_DIVE_H
#define RETAIL_MAGIC_DIVE_H

#include "effect.h"

// The caster comes down on one target after another, and a burst swells where he hits.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the burst: its scale
    s16 yaw;
    s16 pad16[2];
    s16 hit;
    s16 target;
    s16 caster;
} HOST_SLOT MagicDiveEffect;

extern MagicDiveEffect g_BattleEffectSlots[];

#define BURST_VERTICES 122
extern SVECTOR g_MagicBurstFrom[BURST_VERTICES];
extern SVECTOR g_MagicBurstTo[BURST_VERTICES];

#define HIT_COUNT 6
extern s16 g_MagicDiveFrames[HIT_COUNT]; // when each dive begins

#endif

#ifndef MAGIC_SLDFANG_H
#define MAGIC_SLDFANG_H

#include "effect.h"
#include "attack_target.h"

#define SPARKS 222

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the sparks: vx is their number
    s16 size;         // of the sparks: the index of the first
    s16 pad16[5];
} HOST_SLOT MagicFangEffect;

typedef struct {
    s16 hidden;
    s16 pad2;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14;
    s16 size;
} MagicSpark;

extern MagicFangEffect g_BattleEffectSlots[];
MagicSpark g_MagicSparks[SPARKS];
s32 g_MagicNextSpark;

void MagicDrawDust(void);
void MagicDrawSparks(void);

#endif

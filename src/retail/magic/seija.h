#ifndef RETAIL_MAGIC_SEIJA_H
#define RETAIL_MAGIC_SEIJA_H

#include "effect.h"

#define HIT_COUNT 15

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[3];
    s16 kind;
    s16 pad1C;
    s16 caster;
} HOST_SLOT MagicSwordEffect;

extern MagicSwordEffect g_BattleEffectSlots[];
extern s16 g_MagicJumpFrames[HIT_COUNT + 1];
s16 g_MagicHitFrames[HIT_COUNT];

void MagicUpdateSword(void);
void MagicDrawSpark(void);
void MagicUpdatePillar(void);

#endif

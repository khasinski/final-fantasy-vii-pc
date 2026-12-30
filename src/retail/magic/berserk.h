#ifndef MAGIC_BERSERK_H
#define MAGIC_BERSERK_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 caster;
    SVECTOR pos;
    SVECTOR velocity;
    s16 depth;
    s16 pad1A[3];
} HOST_SLOT MagicBerserkEffect;

extern MagicBerserkEffect g_BattleEffectSlots[];

void MagicDrawFlame(void);
void MagicDrawCracks(void);
void MagicDrawSteam(void);
void MagicSpawnRage(s32 target, s32 caster);

#endif

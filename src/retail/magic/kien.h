#ifndef MAGIC_KIEN_H
#define MAGIC_KIEN_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is; of the burst: its rotation
    s16 target;
    s16 caster;
    s16 animation; // of a slash
    s16 heading;
    s16 pad1C[2];
} HOST_SLOT MagicBladeEffect;

#define SLASH_KINDS 6

extern MagicBladeEffect g_BattleEffectSlots[];

void MagicDrawBurst(void);

#endif

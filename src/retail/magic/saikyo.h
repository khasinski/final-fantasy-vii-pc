#ifndef MAGIC_SAIKYO_H
#define MAGIC_SAIKYO_H

#include "effect.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle; // of a rock
    s16 kind;  // which picture of a ring or a stone, which model of a rock
    s16 pad18[4];
} HOST_SLOT MagicWaveEffect;

#define RING_KINDS 7

extern MagicWaveEffect g_BattleEffectSlots[];
extern MagicWaveEffect g_BattleDetachedSlots[];
extern s32 g_MagicWaveModel[];
extern s32 g_MagicWaveGroundModel[];

void MagicDrawRing(void);
void MagicDrawBlast(void);
void MagicDrawWave(void);

#endif

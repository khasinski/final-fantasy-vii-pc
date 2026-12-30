#ifndef RETAIL_MAGIC_WAVE_H
#define RETAIL_MAGIC_WAVE_H

#include "effect.h"

// The wave of otsunami (enemy attack 26) and gesui (72 and 73).
s16 g_MagicTargets;
extern s16 g_MagicWaveDirection;   // 1 or -1 along z
s16 g_MagicSineTable[4096]; // the whole circle

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR origin; // where the caster and the targets are, only used at the start for the direction
    SVECTOR target;
    s16 pad14[6];
} HOST_SLOT MagicWaveEffect;

void MagicDrawWave(void);
void MagicUpdateWave(void);

#endif

#ifndef RETAIL_MAGIC_SUMI_H
#define RETAIL_MAGIC_SUMI_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 size; // of the flying ink: which of the sizes in g_MagicInkSizes
    s16 kind; // of a blot: which of g_MagicBlotFrames
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicInkEffect;

extern MagicInkEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSplash;

void MagicDrawSplash(void);

#endif

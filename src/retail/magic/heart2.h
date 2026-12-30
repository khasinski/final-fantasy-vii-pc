#ifndef MAGIC_HEART2_H
#define MAGIC_HEART2_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 target;
    s16 pad18[4];
} HOST_SLOT MagicHeartEffect;

#define GROUND_GROW_FRAMES 20
#define GROUND_HOLD_FRAMES 40
#define GROUND_SHRINK_FRAMES 10
#define PILLAR_GROW_FRAMES 20
#define PILLAR_HOLD_FRAMES 30
#define PILLAR_FADE_FRAMES 10
#ifndef SPARKLE_FRAMES
#define SPARKLE_FRAMES 32
#endif
#define DYING_FRAMES 30

extern MagicHeartEffect g_BattleEffectSlots[];
s32 g_MagicGroundScale;
s32 g_MagicPillarScale;
u16 g_MagicPalettes[15][16];

void MagicDrawGround(void);
void MagicDrawSparkle(void);
void MagicDrawPillar(void);
void MagicUpdateDying(void);

#endif

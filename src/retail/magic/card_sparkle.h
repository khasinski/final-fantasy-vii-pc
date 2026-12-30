#ifndef RETAIL_MAGIC_CARD_SPARKLE_H
#define RETAIL_MAGIC_CARD_SPARKLE_H

#include "effect.h"

#define SPAWN_FRAMES 30 // of a target

#define SCRATCH_SPRITE ((BattleSpriteDesc*)PSX_SCRATCHPAD(0x000))

// Sparkles over the target (carel, mdance, heart1, spade2).
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    u8 pad0C;
    u8 row; // of the texture, as its v; one shape on each
    s16 clut;
    s16 scale;
    s16 target; // of the task that spawns the sparkles, like the next
    s16 part;   // the bone of the last sparkle
    s16 tpage;
    s16 pad18[4];
} HOST_SLOT MagicSparkleEffect;

extern MagicSparkleEffect g_BattleEffectSlots[];

void MagicDrawSparkle(void);
void MagicUpdateSparkles(void);
void MagicUpdateMixedSparkles(void);

#endif

#ifndef MAGIC_BRAND_H
#define MAGIC_BRAND_H

#include "effect.h"

// Three bolts of lightning, then sparks, rings one above the other and a wave on the ground.
typedef struct {
    s16 startFrame; // of the attack: its target; of a bolt or a spark: which picture or animation
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a bolt: its rotation
    s16 depth;
    s16 size;
    s16 pad18[4];
} HOST_SLOT MagicBrandEffect;

extern MagicBrandEffect g_BattleEffectSlots[];
extern SpriteAnim g_MagicSparkA;

void MagicSpawnBrand(s32 target, s32 caster);
void MagicUpdateSounds(void);

#endif

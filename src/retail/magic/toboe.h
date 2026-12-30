#ifndef RETAIL_MAGIC_TOBOE_H
#define RETAIL_MAGIC_TOBOE_H

#include "effect.h"
#include "hit_draw.h"

// A ring of sound, a star (onpa), a circle (toboe), or the attack that starts them.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 scale;
    s16 pad16;
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicWaveEffect;

#define RING_FRAMES 20 // to the target

extern MagicWaveEffect g_BattleEffectSlots[];

void MagicDrawCircle(void); // toboe
void MagicDrawStar(void);   // onpa
void MagicDrawRing(void);
void MagicUpdateWaves(void);
void MagicSpawnWaves(s32 target, s32 caster);

#endif

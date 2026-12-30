#ifndef MAGIC_FIREBALL_H
#define MAGIC_FIREBALL_H

#include "effect.h"
#include "targets.h"
#include "hit_draw.h"

#define FLIGHT_FRAMES 8

// The fireball, its explosions and debris, or the controller.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // the controller keeps the position of the target here
    s16 pad14;
    s16 shape;
    s16 pad18[2];
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicFireballEffect;

extern MagicFireballEffect g_BattleEffectSlots[];
extern MagicFireballEffect g_BattleDetachedSlots[];

void MagicDrawExplosion(void);
void MagicDrawFireball(void);
void MagicUpdatePath(void);

#endif

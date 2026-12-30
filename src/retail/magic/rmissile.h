#ifndef RETAIL_MAGIC_RMISSILE_H
#define RETAIL_MAGIC_RMISSILE_H

#include "effect.h"
#include "hit_draw.h"

// One layout for the tasks of the attack: itself, its missiles, the whirl, the blast and the debris.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 yaw;
    s16 pad16;
    s16 picture; // of the debris; also set for the whirl and its dust, which do not read it
    s16 drop;    // of a missile that leaves the tube: added to vy, so it sinks
    s16 target;
    s16 caster;
} HOST_SLOT MagicMissileEffect;

extern MagicMissileEffect g_BattleEffectSlots[];
extern MagicMissileEffect g_BattleDetachedSlots[];

void MagicUpdateAttack(void);
void MagicDrawWhirl(void);

#endif

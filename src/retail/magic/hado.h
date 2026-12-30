#ifndef MAGIC_HADO_H
#define MAGIC_HADO_H

#include "effect.h"
#include "targets.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad[5];
    s16 caster;
} HOST_SLOT MagicHadoEffect;

#ifndef HADO_BONE
#define HADO_BONE PART_MOUTH // where the caster gathers the energy
#endif

#define VOLLEY_SPEED 600

extern MagicHadoEffect g_BattleEffectSlots[];
extern MagicHadoEffect g_BattleDetachedSlots[];
s16 g_MagicTargets;
SVECTOR g_MagicCenter; // the middle of the targets

void MagicUpdateHado(void);
void MagicDrawGlow(void);
void MagicDrawVolley(void);

#endif

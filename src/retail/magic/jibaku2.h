#ifndef MAGIC_JIBAKU2_H
#define MAGIC_JIBAKU2_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: the place of the caster
    s16 elevation;    // of a spike
    s16 kind;         // of a burst: its picture; of a spike: its heading; of debris: its sprite
    s16 pad18[2];
    s16 target;
    s16 caster;
} HOST_SLOT MagicBlastEffect;

// Kinds of bursts. The first ones are the same lightning, mirrored in four ways.
#define BURST_LIGHTNING_KINDS 4
#define BURST_ARC 4       // electric arcs
#define BURST_EXPLOSION 5 // a cloud of fire that flies away
#define BURST_FLASH 6
#define BURST_KINDS 7

extern MagicBlastEffect g_BattleEffectSlots[];
extern MagicBlastEffect g_BattleDetachedSlots[];

void MagicDrawBurst(void);
void MagicUpdateDarkness(void);
void MagicDrawSpike(void);
void MagicDrawDust(void);

#endif

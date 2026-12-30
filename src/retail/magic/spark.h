#ifndef MAGIC_SPARK_H
#define MAGIC_SPARK_H

#include "effect.h"
#include "attack_target.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;      // pad: of a thread, how far it moves along its direction in a frame
    SVECTOR velocity; // of a thread: its direction; of an arc, vx: its yaw, 0 or half a turn
    s32 pad14;
    s16 size;   // of the attack: half the width of the box around the targets
    s16 growth; // what size gains in a frame; of arcs and bursts: the grey; of the attack: half the height of the box
    s16 step;   // of a flash: the number of its scale; of a thread: its frames
    s16 pad1E;
} HOST_SLOT MagicSparkEffect;

// How a target shakes: from side to side, a step a frame.
typedef struct {
    s16 phase; // odd: it starts to the other side
    s16 pad2[2];
    s16 count; // of the steps
} MagicShake;

extern MagicSparkEffect g_BattleEffectSlots[];
s32 g_MagicTargets;
SVECTOR g_MagicCasterPos; // pad: its radius

void MagicDrawFlash(void);
void MagicDrawGlow(void);
void MagicDrawThread(void);
void MagicDrawBeam(void);

#endif

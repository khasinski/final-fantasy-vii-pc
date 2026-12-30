#ifndef MAGIC_TRIANGLE_H
#define MAGIC_TRIANGLE_H

#include "effect.h"

// Triangle Attack: a pyramid flies above the target and sinks onto it, then lightning strikes there.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;      // of the whole effect: where the caster is; nothing reads it
    SVECTOR velocity; // of a bolt: its angles; of the whole effect: where the target is
    s16 type;
    s16 angle;
    s16 scale;
    s16 pad1A;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicTriangleEffect;

#define BURST_SPARKS 4
#define FLIGHT_START 15 // until then the triangle appears
#define FLIGHT_FRAMES 5
#define TRIANGLE_FRAMES 40
#define RING_FRAMES 20
#define FLASH_FRAMES 20
#define UPDATE_FRAMES 80

extern MagicTriangleEffect g_BattleEffectSlots[];
extern MagicTriangleEffect g_BattleDetachedSlots[];

void MagicDrawBurst(void);
void MagicDrawBolt(void);
void MagicDrawTriangle(void);

#endif

#ifndef RETAIL_MAGIC_JAMMER_H
#define RETAIL_MAGIC_JAMMER_H

#include "effect.h"
#include "hit_draw.h"

// Coloured rings fly from the caster to the target, where a pulse widens and glints light up, in jammer2 with coloured
// puffs and in daionpa with bursts among them. MagicDrawPuff draws all three.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target (or targets' centre) is
    s16 kind;         // of a ring: its picture; of a puff: its animation
    s16 yaw;          // of a ring: towards the target; nothing reads it
    s16 scale;        // of a puff: set, but nothing reads it
    s16 pad1A;
    s16 target;
    s16 caster; // nothing reads it
} HOST_SLOT MagicJammerEffect;

extern MagicJammerEffect g_BattleEffectSlots[];

#define RING_FRAMES 20
#define RING_FLIGHT 15 // frames to the target
#define RING_SPAWN_FRAMES 20
#define RING_KINDS 7
#define PUFF_KINDS 3 // of jammer: only the glints
#define PUFF_SPREAD 600

void MagicDrawPuff(void);
void MagicDrawScreenWave(void);
void MagicDrawRing(void);
void MagicUpdateAttack(void);

#endif

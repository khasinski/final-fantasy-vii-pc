#ifndef MAGIC_KONA_H
#define MAGIC_KONA_H

#include "effect.h"
#include "launch.h"

// A thread of orbs flies from the caster to the target, where a disc of light opens and powder sinks around it.
#define ORB_COUNT 150

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR targetPos; // of the attack: where the target is
    s16 angle;
    s16 pad16;
    s16 speed;
    s16 kind; // of a sparkle: its picture. Only kind 0 is started, never the splash
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicPowderEffect;

// Slots of their own, laid out like those of the effects.
typedef struct {
    s16 state; // 0 when free, 1 while in use, EFFECT_DONE at its end
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle;
    s16 radius;
    s16 scale;
    s16 picture;
    s16 pad1C[2];
} MagicOrb;

extern MagicPowderEffect g_BattleEffectSlots[];
MagicOrb g_MagicOrbs[ORB_COUNT];
s16 g_MagicOrbIndex;
extern s16 g_MagicFlashDone;

void MagicDrawFlash(void);
void MagicDrawOrb(void);
void MagicUpdatePath(void);
s16 MagicAddOrb(void);

#endif

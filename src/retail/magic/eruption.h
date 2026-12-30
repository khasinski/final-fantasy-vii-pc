#ifndef MAGIC_ERUPTION_H
#define MAGIC_ERUPTION_H

#include "effect.h"

// Water or lava shoots up from the caster and falls down. The variants of each part are the small files that set
// macros and include it: _steam with a white flash, _lava red, for one target, _all red, for all of them.

#define ERUPTION_PARTICLES 300
#define SPURT_FRAMES 60 // new particles come up, and the hit is at the end

typedef struct {
    s16 startFrame;
    s16 frame;
    u8 pad4[20];
    s16 target;
    u8 pad1A[6];
} HOST_SLOT MagicEruptionEffect;

typedef struct {
    s16 active;
    s16 frame; // starts to count when the particle falls
    s16 scale;
    s16 pad6;
    SVECTOR pos;
    SVECTOR velocity;
} MagicParticle;

extern MagicEruptionEffect g_BattleEffectSlots[];
MagicParticle g_MagicParticles[ERUPTION_PARTICLES];
extern SpriteRenderDesc g_MagicParticle;
SVECTOR g_MagicPathStart;
s16 g_MagicTargets;
s16 g_MagicFlashLevel;

void MagicDrawEruption(void);
void MagicUpdatePath(void);

#endif

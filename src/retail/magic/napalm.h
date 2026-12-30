#ifndef MAGIC_NAPALM_H
#define MAGIC_NAPALM_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the path: the target's place
    s16 angle;        // the heading of the missile
    s16 pad16[2];
    s16 type; // of a puff; of the debris: its picture
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicNapalmEffect;

#ifndef FLIGHT_FRAMES
#define FLIGHT_FRAMES 10 // of the missile
#endif

// Types of puffs: their pictures and sizes. napalm has only the first two.
enum {
    PUFF_LAUNCH, // flies apart where the missile starts
    PUFF_SPARK,  // stays behind a spark
    PUFF_DUST,   // the dust around the explosion; MagicDrawDust draws it, but does not read the type
    PUFF_TRAIL   // stays behind the missile
};

extern MagicNapalmEffect g_BattleEffectSlots[];
extern MagicNapalmEffect g_BattleDetachedSlots[];
extern s32 g_MagicExplosionModel[]; // a dome that becomes a mushroom cloud

void MagicDrawPuff(void);
void MagicDrawDust(void);
void MagicUpdateSpark(void);
void MagicDrawMissile(void);

void MagicDrawExplosion(void);

#endif

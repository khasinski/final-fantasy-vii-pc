#ifndef MAGIC_DYNAMITE_H
#define MAGIC_DYNAMITE_H

#include "effect.h"

// The caster lights the fuse of a stick of dynamite and throws it at the group, where it goes off.
#define THROW_FRAMES 20 // on its way

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 heading;
    s16 pad16[2];
    s16 picture;
    s16 pad1C;
    s16 caster;
} HOST_SLOT MagicBombEffect;

extern MagicBombEffect g_BattleEffectSlots[];

void MagicDrawStick(void);
void MagicDrawHeldStick(void);

#endif

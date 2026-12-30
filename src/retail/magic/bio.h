#ifndef MAGIC_BIO_H
#define MAGIC_BIO_H

#include "effect.h"

// One layout for the tasks of bio, biora, bioga1 and bioga2.
typedef struct {
    s16 startFrame; // of a blob: which of the models it is
    s16 frame;
    s16 target;
    s16 caster;
    SVECTOR pos;
    s16 size;
    s16 speed;
    s16 pad14[6];
} HOST_SLOT MagicBioEffect;

extern MagicBioEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicSlime;
SpriteRenderDesc g_MagicBubbles;

void MagicDrawSlime(void);
void MagicDrawBubbles(void);

#endif

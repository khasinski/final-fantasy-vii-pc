#ifndef MAGIC_FLIP_H
#define MAGIC_FLIP_H

#include "effect.h"

// The two pages of primitives take turns by this index; select.c goes by the display buffer instead.
typedef struct {
    s16 startFrame;
    s16 page;
    u8 pad[28];
} HOST_SLOT MagicPageEffect;

extern MagicPageEffect g_BattleEffectSlots[];

#endif

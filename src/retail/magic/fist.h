#ifndef MAGIC_FIST_H
#define MAGIC_FIST_H

#include "effect.h"

// Fists fly from the caster to the target (punch, shield).
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // the effect itself keeps the target's place here
    s16 pad14;
    s16 hand;
    s16 pad18[2];
    s16 target;
    s16 caster;
} HOST_SLOT MagicFistEffect;

extern MagicFistEffect g_BattleEffectSlots[];
extern s16 g_MagicBothFists;
s16 g_MagicFlashLevel;
s16 g_MagicFlightTime;

void MagicFlashScreen(void);
void MagicMoveFist(void);
void MagicUpdateFists(void);
void MagicLaunch(s32 targetMask, s32 caster);

#endif

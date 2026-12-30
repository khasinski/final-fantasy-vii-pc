//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "launch.h"

typedef struct {
    s16 target;
    s16 frame;
    SVECTOR pos;
    u8 pad[20];
} HOST_SLOT MagicTargetEffect;

extern MagicTargetEffect g_BattleEffectSlots[];
void MagicUpdateTarget(void);

// Starts the effect on one target with its number, where the other tasks have startFrame, and its place.
void MagicAttachTarget(s32 target, s32 caster) {
    MagicTargetEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTarget)];

    effect->target = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
}

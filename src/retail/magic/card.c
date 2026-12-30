//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "attack_target.h"

void MagicBeginAnimation(void);
extern EffectSlot g_BattleEffectSlots[];

// Notes the caster and the first target; MagicBeginAnimation of the effect goes on from there. Not only for the cards:
// dise, lunatic and night use it too, and weapon_start.c is the same for the thrown weapons, which have no texture to
// load here.
void MagicStart(s32 targetMask, s32 caster) {
    s32 i;
    s32 count;

    START_PAGE_TASK();
#ifndef MAGIC_WEAPON
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
#endif
    g_MagicTargetMask = targetMask;
    COUNT_TARGETS(i, count, (targetMask >> i) & 1, g_MagicFirstTarget);
    g_MagicCaster = caster;
    BattleEffectRegister(MagicBeginAnimation);
}

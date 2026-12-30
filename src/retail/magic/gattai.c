//! PSYQ=3.3 CC1=2.6.3

#include <battle/battle_private.h>
#include <magic/magic_private.h>

void MagicWaitForMerge(void) {
    if (g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].base.id = EFFECT_DONE;
    }
    g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft--;
}

// Grow one party member and fade out the other two.
s32 MagicStart(s32 targetMask, s32 caster) {
    s32 slot;

    slot = BattleEffectRegister(MagicWaitForMerge);
    g_BattleEffectSlots[slot].fade.framesLeft = 30;
    slot = BattleDetachedRegister(BattleModelScaleTick);
    g_BattleDetachedSlots[slot].modelScale.framesLeft = 16;
    g_BattleDetachedSlots[slot].modelScale.actor = caster;
    g_BattleDetachedSlots[slot].modelScale.scaleStep = 256;
    g_BattleModelFadeFrames = 14;
    BattlePlaySoundCentered(SFX_SUMMON_DISAPPEAR);
    if (caster == 0) {
        g_BattleModels[1].animControlFlags |= ANIM_CTRL_FADE_OUT;
        g_BattleModels[2].animControlFlags |= ANIM_CTRL_FADE_OUT;
    }
    if (caster == 1) {
        g_BattleModels[0].animControlFlags |= ANIM_CTRL_FADE_OUT;
        g_BattleModels[2].animControlFlags |= ANIM_CTRL_FADE_OUT;
    }
    if (caster == 2) {
        g_BattleModels[0].animControlFlags |= ANIM_CTRL_FADE_OUT;
        g_BattleModels[1].animControlFlags |= ANIM_CTRL_FADE_OUT;
    }
    return 0;
}

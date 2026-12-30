//! PSYQ=3.3 CC1=2.6.3

#include "fist.h"

#ifndef FIST_SOUND
#define FIST_SOUND 0x163
#endif

void MagicAttachTarget(s32 target, s32 caster) {
    MagicFistEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFists)];

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->caster = caster;
    effect->target = target;
}

void MagicLaunch(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targetMask, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(FIST_SOUND, caster, 0);
}

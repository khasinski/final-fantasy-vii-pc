//! PSYQ=3.3 CC1=2.6.3
#include "mortar.h"

// One attack for each target
void MagicAttachTarget(s32 target, s32 caster) {
    MagicMortarEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMortar)];

    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
    BattlePlaySoundAtActor(SFX_GRENADE, caster, 0);
}

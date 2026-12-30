//! PSYQ=3.3 CC1=2.6.3

#include "rmissile.h"

void MagicAttachTarget(s32 target, s32 caster) {
    MagicMissileEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
}

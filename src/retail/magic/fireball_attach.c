//! PSYQ=3.3 CC1=2.6.3

#include "fireball.h"

void MagicAttachTarget(s32 target, s32 caster) {
    MagicFireballEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    BattlePlaySoundAtActor(0x163, caster, 0);
}

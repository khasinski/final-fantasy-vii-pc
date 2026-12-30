//! PSYQ=3.3 CC1=2.6.3
#include "jammer.h"

s32 g_MagicTargets;

#define ATTACK_GREEN 0x20 // of the stage's far color
#define ATTACK_BLUE 0
#define ATTACK_PUFF_KINDS 10
#include "jammer_attack.c"

void MagicStart(s32 targets, s32 caster) {
    MagicJammerEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattlePlaySoundAtActor(0x11E, caster, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
#ifndef RETAIL_JP
    BattleStartStageFade(0xF00, 10);
    g_BattleStageTint.color.r = 0;
    g_BattleStageTint.color.g = ATTACK_GREEN;
    g_BattleStageTint.color.b = ATTACK_BLUE;
#endif
}

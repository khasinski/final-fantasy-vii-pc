//! PSYQ=3.3 CC1=2.6.3

#include "bolt.h"

void MagicStart(s32 targetMask, s32 caster) {
    MagicBoltEffect* effect;

    if (!g_BattleEffectOnlyAction) {
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targetMask;
    BattleEntityGetCenter(targetMask, &g_MagicTargetCenter);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBolt)];
    effect->caster = caster;
    effect->target = g_BattleHitActor;
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x56);
}

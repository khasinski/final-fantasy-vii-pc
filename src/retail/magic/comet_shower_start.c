//! PSYQ=3.3 CC1=2.6.3

#include "cometeo.h"

s32 g_MagicTargets;

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targetMask;
    g_MagicCaster = caster;
    BattleEntityGetCenter(targetMask, &g_MagicCenter);
    if (!g_BattleEffectOnlyAction) {
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShower)].startFrame = 0;
    BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattleEntityGetStereoPan(targetMask), SFX_COMETEOR, 0x19C);
}

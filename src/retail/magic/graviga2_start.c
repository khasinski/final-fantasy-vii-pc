//! PSYQ=3.3 CC1=2.6.3

#include "dispatch.h"
#include "graviga2.h"

void MagicStart(s32 targets, s32 unusedCaster) {
    if (!g_BattleEffectOnlyAction) {
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    g_MagicCenter.vy -= 1000;
    BattleEffectRegister(MagicUpdateAttack);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x93);
}

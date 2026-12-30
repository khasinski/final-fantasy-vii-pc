//! PSYQ=3.3 CC1=2.6.3
#include "bioga2.h"

void MagicStart(s32 targets, s32 caster) {
    if (!g_BattleEffectOnlyAction) {
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
        BattleSetLoadTimToVram(g_MagicSmokeTexture, 0, 0, 0);
    }
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    BattleEffectRegister(MagicUpdateBioga);
}

//! PSYQ=3.3 CC1=2.6.3
#include "rollfire.h"

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleEffectRegister(MagicFlipPage);
    BattleEffectRegister(MagicUpdateRoll);
}

//! PSYQ=3.3 CC1=2.6.3
#include "berserk.h"

void MagicStart(s32 targets, s32 caster) {
    s32 step = 0;

    if (BattleCountSetBits(targets) >= 4) {
        step = 8;
    }
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, step, MagicSpawnRage);
}

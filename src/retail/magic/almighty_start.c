//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

void MagicStart(s32 targets, s32 caster) {
    s32 count;

    BattleEffectRegister(MagicFlipPage);
    count = BattleCountSetBits(targets);
    g_MagicSparkleCount = count == 1 ? 6 : 3;
    MagicAnimationRegister(targets, caster, count >= 4 ? 10 : 0, MagicSpawnSparkles);
    g_BattleReflectTargetMask = 0;
}

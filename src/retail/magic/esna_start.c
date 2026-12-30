//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

#ifndef CURE_SOUND
#define CURE_SOUND SFX_ESUNA
#endif

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    g_MagicTargetCount = BattleCountSetBits(targets);
    g_MagicSparkleCount = g_MagicTargetCount == 1 ? 6 : 3;
    MagicAnimationRegister(targets, caster, g_MagicTargetCount >= 4 ? 10 : 0, MagicSpawnSparkles);
    if (g_MagicTargetCount < 4) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), CURE_SOUND);
    }
}

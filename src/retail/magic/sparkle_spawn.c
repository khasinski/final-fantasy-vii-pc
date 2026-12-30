//! PSYQ=3.3 CC1=2.6.3
#include "rising_sparkle.h"

void MagicSpawnSparkles(s32 target, s32 caster) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->target = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->pos.vy = 0;
    if (g_MagicTargetCount >= 4) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SPARKLE_SOUND);
    }
}

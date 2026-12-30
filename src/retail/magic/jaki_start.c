//! PSYQ=3.3 CC1=2.6.3
#include "jaki.h"
#include "launch.h"

#define MAX_PARTICLES 14 // of each kind in a frame

// The more targets, the fewer particles each of them gets.
void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    g_MagicSparkCount = g_MagicStreakCount = MAX_PARTICLES / BattleCountSetBits(targets);
    MagicClearParticles();
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicAttachTarget);
    BattleEffectRegister(MagicUpdateParticles);
    BattleEffectRegister(MagicUpdateFlashes);
}

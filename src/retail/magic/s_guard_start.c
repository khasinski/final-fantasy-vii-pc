//! PSYQ=3.3 CC1=2.6.3
#include "s_guard.h"
#include "launch.h"

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicClearParticles();
    BattleEffectRegister(MagicDrawParticles);
    g_MagicTargets = targets;
    MagicAnimationRegister(targets, caster, 0, MagicAttachTarget);
    BattleEffectRegister(MagicUpdateSound);
}

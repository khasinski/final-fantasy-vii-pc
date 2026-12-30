//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"
#include "launch.h"

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    g_MagicCaster = caster;
    if (!g_BattleEffectOnlyAction) {
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    }
    MagicAnimationRegister(targetMask, caster, 0, MagicAttachTarget);
}

//! PSYQ=3.3 CC1=2.6.3
#include "graviga1.h"
#include "launch.h"

void MagicStart(s32 targetMask, s32 caster) {
    s32 i;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    for (i = 0; i < STREAK_COUNT; i++) {
        g_MagicStreaks[i].startFrame = EFFECT_DONE;
    }
    MagicAnimationRegister(targetMask, caster, 8, MagicAttachTarget);
}

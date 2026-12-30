//! PSYQ=3.3 CC1=2.6.3
#include "angermax.h"

void MagicStart(s32 targets, s32 caster) {
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHits)].startFrame = 0;
}

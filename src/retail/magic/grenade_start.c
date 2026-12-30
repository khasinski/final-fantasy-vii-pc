//! PSYQ=3.3 CC1=2.6.3
#include "grenade.h"

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    BattleEntityGetCenter(g_MagicTargets = targets, &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)].pos);
}

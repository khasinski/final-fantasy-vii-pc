//! PSYQ=3.3 CC1=2.6.3
#include "seija.h"

s16 g_MagicTargets; // never read, like the center
SVECTOR g_MagicCenter;

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &g_MagicCenter);
    g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSword)].caster = caster;
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.b = 0x40;
    BattleStartStageFade(0x1000, 10);
}

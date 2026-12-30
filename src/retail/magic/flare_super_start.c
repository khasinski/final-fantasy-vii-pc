//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "flare_super.h"

void MagicStart(s32 targets, s32 unusedCaster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicUpdateVeil);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    g_MagicVeil.color.cd = 0;
}

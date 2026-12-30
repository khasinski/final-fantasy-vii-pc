//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];
s32 g_MagicArcCount; // not read
extern u32 g_MagicTim[];

void MagicStart(s32 targets, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTim, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicArcCount = 0;
}

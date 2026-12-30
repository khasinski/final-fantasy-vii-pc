//! PSYQ=3.3 CC1=2.6.3
#include "kyogiri.h"

extern s32 g_MagicEntryData[];

// Returns the animations of the caster for this limit break, which the battle sets.
s32* MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicSpawnCuts);
    return g_MagicEntryData;
}

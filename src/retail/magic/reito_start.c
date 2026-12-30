//! PSYQ=3.3 CC1=2.6.3
#include "reito.h"

#ifdef RETAIL_JP
#define TINT_LEVEL 0xC00
#else
#define TINT_LEVEL 0xB00
#endif

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x65, caster, 0);
    MagicSortShards();
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
    g_BattleStageTint.color.b = 0x40;
    BattleStartStageFade(TINT_LEVEL, 10);
}

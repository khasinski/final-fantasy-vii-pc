//! PSYQ=3.3 CC1=2.6.3
#include "yu_waku.h"

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0x7D, caster, AKAO_PAN_CENTER);
    g_BattleStageTint.color.r = 0x40;
    g_BattleStageTint.color.g = 0x20;
    g_BattleStageTint.color.b = 0x60;
    BattleStartStageFade(0x1000, 10);
}

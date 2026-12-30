//! PSYQ=3.3 CC1=2.6.3
#include "bacume.h"
#include "launch.h"

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    for (i = 0; i < TRAIL_COUNT; i++) {
        g_MagicTrails[i].active = 0;
    }
    BattlePlaySoundAtActor(SFX_WIND_GUST, caster, AKAO_PAN_CENTER);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0xC00, 8);
}

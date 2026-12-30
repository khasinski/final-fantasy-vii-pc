//! PSYQ=3.3 CC1=2.6.3
#include "awa.h"

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0x11F, caster, AKAO_PAN_CENTER);
    for (i = 0; i < SPARK_COUNT; i++) {
        g_MagicSparks[i].active = 0;
    }
}

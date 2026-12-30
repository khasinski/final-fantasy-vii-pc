//! PSYQ=3.3 CC1=2.6.3
#include "cbreath.h"
#include "launch.h"

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0xB0, caster, AKAO_PAN_CENTER);
    for (i = 0; i < MOTE_COUNT; i++) {
        g_MagicMotes[i].used = 0;
    }
}

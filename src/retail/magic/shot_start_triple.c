//! PSYQ=3.3 CC1=2.6.3

#include "shot.h"
#include "launch.h"

void MagicStart(s32 targetMask, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0x188, caster, AKAO_PAN_CENTER);
}

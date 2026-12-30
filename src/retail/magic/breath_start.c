//! PSYQ=3.3 CC1=2.6.3

#include "breath.h"
#include "play_sound.h"
#include "launch.h"

void MagicStart(s32 targetMask, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targetMask, caster, 4, MagicSpawnPath);
    PLAY_SOUND(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, 0xB2);
    BattleEffectRegister(MagicFlipPage);
}

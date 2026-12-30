//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "smkball.h"

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    BattleEffectRegister(MagicUpdateSmoke);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x261);
}

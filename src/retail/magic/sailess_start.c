//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "sailess.h"

extern EffectSlot g_BattleEffectSlots[];

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 1, MagicSpawnDisc);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_SILENCE);
}

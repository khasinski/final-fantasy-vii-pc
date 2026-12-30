//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "launch.h"

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicAttachTarget);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x11E);
}

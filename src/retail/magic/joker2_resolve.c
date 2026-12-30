//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "launch.h"
#include "attack_target.h"

// The card is The World: it stops the target, with the clock and the sound of the effect stop.
void MagicCardResolve(s32 target, s32 caster) {
    MagicAttachTarget(target, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), SFX_STOP);
}

//! PSYQ=3.3 CC1=2.6.3
#include "queik.h"
#include "attack_target.h"

void MagicCardResolve(s32 target, s32 caster) {
    MagicSpawnCrater(target, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), SFX_QUAKE);
}

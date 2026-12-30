//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicIceEffect g_BattleEffectSlots[];

void MagicBeginAnimation(void) {
    MagicIceEffect* effect;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -0x600;
    effect->scale = 0x900;
    g_MagicCenter = effect->pos;
    BattleAkaoCommand(AKAO_PLAY_SLOT1, BattleEntityGetStereoPan(g_MagicTargets), SFX_BLIZZAGA_2);
}

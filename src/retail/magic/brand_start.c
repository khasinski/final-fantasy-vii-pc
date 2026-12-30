//! PSYQ=3.3 CC1=2.6.3
#include "brand.h"

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicSpawnBrand);
    BattleEntityGetCenter(targets, &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSounds)].pos);
}

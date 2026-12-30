//! PSYQ=3.3 CC1=2.6.3

#define HADO_FRAMES 70
#define HADO_LAUNCH_SOUND 0x164
#define HADO_LATE_AIM
#include "hado_update.c"

// Unlike hado_start.c this only looks for the middle of the targets. MagicUpdateHado finds the place of the caster and
// the direction when the caster is ready.
void MagicStart(s32 targetMask, s32 caster) {
    MagicHadoEffect* effect;
    VECTOR forward; // unused, like `direction`: left over, MagicStart in hado_start.c aims with them
    SVECTOR direction;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHado)];
    effect->caster = caster;
    MagicGetTargetCenter(targetMask, &g_MagicCenter);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(4096, 16);
}

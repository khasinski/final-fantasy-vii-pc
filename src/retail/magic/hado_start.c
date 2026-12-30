//! PSYQ=3.3 CC1=2.6.3

#include "hado.h"

// Aim from the caster at the middle of the targets and darken the stage.
void MagicStart(s32 targetMask, s32 caster) {
    MagicHadoEffect* effect;
    VECTOR forward;
    SVECTOR direction;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHado)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[HADO_BONE], &effect->pos);
    MagicGetTargetCenter(targetMask, &g_MagicCenter);
    forward.vx = direction.vx = g_MagicCenter.vx - effect->pos.vx;
    forward.vy = direction.vy = g_MagicCenter.vy - effect->pos.vy;
    forward.vz = direction.vz = g_MagicCenter.vz - effect->pos.vz;
    BattleMatrixFromDirection(&direction, &g_MagicBurstBasis);
    VectorNormal(&forward, &forward);
    effect->velocity.vx = (forward.vx * VOLLEY_SPEED) >> 12;
    effect->velocity.vy = (forward.vy * VOLLEY_SPEED) >> 12;
    effect->velocity.vz = (forward.vz * VOLLEY_SPEED) >> 12;
    effect->caster = caster;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(4096, 16);
}

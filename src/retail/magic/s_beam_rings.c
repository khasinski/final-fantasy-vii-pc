//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"

void MagicDrawBeamRing(void) {
    SBeamEffect* effect = CURRENT_EFFECT;

    g_MagicRingModel.color = (effect->frame << 12) / 3;
    g_MagicRingMat.m[0][0] = g_MagicRingMat.m[1][1] = g_MagicRingMat.m[2][2] = effect->scale;
    g_MagicRingMat.t[0] = effect->pos.vx;
    g_MagicRingMat.t[1] = effect->pos.vy;
    g_MagicRingMat.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicRingMat, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    SetTransMatrix(SCRATCH_MATRIX);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRingModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= 3) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnBeamRings(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SBeamEffect* child;

    if (!g_BattlePaused) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeamRing)];
        child->pos = effect->pos;
        child->scale = (effect->frame * 0xC00) / 13 + 0x400;
        if (effect->frame >= 11) {
            child->frame = effect->frame - 10;
        }
        effect->pos.vy -= 100;
        if (++effect->frame >= 13) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

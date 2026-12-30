//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"
#include "draw_model.h"

extern MagicIceEffect g_BattleEffectSlots[];

extern s32 g_MagicWaveModel[];

// A ring on the ground.
void MagicDrawWave(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;
    s32 frame;

    angles.vx = -0x400;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrixYXZ(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicWaveModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    frame = effect->frame;
    if (frame >= 4) {
        SCRATCH_MODEL->color = (frame - 4) << 9;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 12) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->scale += effect->growth;
        effect->frame++;
    }
}

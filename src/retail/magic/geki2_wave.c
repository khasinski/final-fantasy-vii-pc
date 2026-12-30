//! PSYQ=3.3 CC1=2.6.3
#include "geki2.h"

VECTOR g_MagicColumnScale;
extern SVECTOR g_MagicColumnRotation;
extern ModelRenderDesc g_MagicColumn;
extern SVECTOR g_MagicRingRotation;

void MagicDrawColumn(void) {
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicColumnRotation, &matrix);
    g_MagicColumnScale.vx = g_MagicColumnScale.vz = (rsin(effect->frame * 68) * 0x8000) >> 12;
    g_MagicColumnScale.vy = (rcos(effect->frame * 68) * 0x800) >> 12;
    ScaleMatrix(&matrix, &g_MagicColumnScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicColumn.color = (rcos(effect->frame * 68) * 128) >> 12;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicColumn, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRing(void) {
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicRingRotation, &matrix);
    g_MagicRingScale.vx = g_MagicRingScale.vz = effect->scale;
    ScaleMatrix(&matrix, &g_MagicRingScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicRing.color = rsin(effect->frame * 51);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->speed -= effect->speed / 16;
        effect->scale += effect->speed;
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

#include "geki2_crack.c"

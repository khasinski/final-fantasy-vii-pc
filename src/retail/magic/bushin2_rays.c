//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define RAY_FRAMES 8

// A ray of the orb on the sword, flat to the screen. Widens and gets narrow again. `duration` is its angle.
void MagicDrawBushinRayA(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX mat;
    MATRIX turn; // unused: left over from a model-drawing template
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)mat.t, &flag);
    g_MagicRayRotA.vz = effect->duration;
    RotMatrixYXZ(&g_MagicRayRotA, &mat);
    g_MagicRayScaleA.vx = (rsin(effect->frame << 8) * 0x7F00) >> 12;
    ScaleMatrix(&mat, &g_MagicRayScaleA);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRayModelA, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == RAY_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ray of MagicDrawBurst. It also turns: `duration` is its angle, `scale` its length.
void MagicDrawBushinRayB(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX mat;
    MATRIX turn; // unused: left over from a model-drawing template
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)mat.t, &flag);
    g_MagicRayRotB.vz = effect->duration;
    RotMatrixYXZ(&g_MagicRayRotB, &mat);
    g_MagicRayScaleB.vx = (rsin(effect->frame << 8) * 0x7F00) >> 12;
    g_MagicRayScaleB.vy = effect->scale;
    ScaleMatrix(&mat, &g_MagicRayScaleB);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);
    SetFarColor(0, 0, 0);
    g_MagicRayModelB.color = 0x1000 - ((rsin(effect->frame << 8) * 0x1000) >> 12);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRayModelB, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->duration += 0x60;
        if (++effect->frame == RAY_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

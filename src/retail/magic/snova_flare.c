//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaFastFlareRotation;
extern ModelRenderDesc g_SuperNovaFastFlare;
extern SVECTOR g_SuperNovaSlowFlareRotation;
extern ModelRenderDesc g_SuperNovaSlowFlare;
extern s32* g_SuperNovaWaveMesh;
extern ModelRenderDesc g_SuperNovaRay;
extern VECTOR g_SuperNovaRayScale;
extern s32* g_SuperNovaRayMesh;

void MagicDrawSuperNovaFastFlare(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX spare; // Unused second matrix in the original stack frame.
    VECTOR scale;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)view.t, &flag);
    RotMatrixYXZ(&g_SuperNovaFastFlareRotation, &view);
    scale.vx = scale.vy = scale.vz = (rsin(effect->frame * 51) * effect->scale) >> 12;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaFastFlare.model = g_SuperNovaWaveMesh;
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaFastFlare, &g_CurrentDb->otFront[1], 3, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 20) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaSlowFlare(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX spare; // Unused second matrix in the original stack frame.
    VECTOR scale;
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)view.t, &flag);
    RotMatrixYXZ(&g_SuperNovaSlowFlareRotation, &view);
    scale.vx = scale.vy = scale.vz = (rsin(effect->frame * 34) * effect->scale) >> 12;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaSlowFlare.color = rsin(effect->frame * 34);
    g_SuperNovaSlowFlare.model = g_SuperNovaWaveMesh;
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaSlowFlare, &g_CurrentDb->otFront[1], 3, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 30) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaRay(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX spare; // Unused second matrix in the original stack frame.
    s32 flag;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)view.t, &flag);
    RotMatrixZYX(&effect->rotation, &view);
    g_SuperNovaRayScale.vx = (rsin(effect->frame * 45) * effect->scale) >> 12;
    ScaleMatrix(&view, &g_SuperNovaRayScale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaRay.color = rsin(effect->frame * 22);
    g_SuperNovaRay.model = g_SuperNovaRayMesh;
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaRay, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 45) {
        effect->startFrame = EFFECT_DONE;
    }
}

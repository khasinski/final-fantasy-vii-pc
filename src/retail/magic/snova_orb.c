//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include "view.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern ModelRenderDesc g_SuperNovaOrb;
extern s32* g_SuperNovaCoreMesh;
extern s32* g_SuperNovaOrbInnerMesh;
extern s32* g_SuperNovaOrbOuterMesh;

void MagicDrawSuperNovaOrb(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX spare; // Unused second matrix in the original stack frame.
    VECTOR scale;
    SVECTOR rotation;

    rotation.vx = effect->frame * 32;
    rotation.vy = effect->frame * 16;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &view);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaOrb.model = g_SuperNovaCoreMesh;
    g_SuperNovaOrb.flags = 0;
    g_SuperNovaOrb.color = 128;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaOrb, &g_CurrentDb->ot[32], 12, g_BattlePrim);

    rotation.vx = effect->frame * 32;
    rotation.vy = effect->frame * -32;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &view);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaOrb.model = g_SuperNovaCoreMesh;
    g_SuperNovaOrb.flags = MODEL_SEMI_TRANS;
    g_SuperNovaOrb.color = 128;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaOrb, &g_CurrentDb->ot[-8], 12, g_BattlePrim);

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->frame * 16;
    MagicSetViewTransform(&effect->pos, &rotation, (effect->scale * 31) >> 5, 0);
    g_SuperNovaOrb.model = g_SuperNovaOrbInnerMesh;
    g_SuperNovaOrb.color = 64;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaOrb, g_CurrentDb->ot, 12, g_BattlePrim);

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->frame * -16;
    MagicSetViewTransform(&effect->pos, &rotation, (effect->scale * 31) >> 5, 0);
    g_SuperNovaOrb.model = g_SuperNovaOrbOuterMesh;
    g_SuperNovaOrb.color = 64;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaOrb, g_CurrentDb->ot, 12, g_BattlePrim);

    if (!g_BattlePaused) {
        if (effect->frame >= 24) {
            effect->scale += 18;
        }
        if (++effect->frame == 364) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

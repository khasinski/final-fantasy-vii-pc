//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaSceneryRotation;
extern VECTOR g_SuperNovaSceneryScale;
extern ModelRenderDesc g_SuperNovaScenery;
extern s32* g_SuperNovaSceneryMesh;
extern SVECTOR g_SuperNovaObjectRotation;
extern ModelRenderDesc g_SuperNovaObject;
extern s32** g_SuperNovaObjectMeshes[];
extern SpriteRenderDesc g_SuperNovaBillboard;
extern SpriteAnim** g_SuperNovaBillboardFrames[];

void MagicDrawSuperNovaScenery(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX rotation; // Unused. Preserves the second matrix slot in the original stack frame.

    RotMatrixZYX(&g_SuperNovaSceneryRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaSceneryScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaScenery.model = g_SuperNovaSceneryMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaScenery, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (effect->frame == 90) {
            effect->pos.vx = -200;
            effect->pos.vy = 900;
            effect->pos.vz = 16000;
        }
        if (++effect->frame == 118) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSuperNovaObject(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    VECTOR scale;

    scale.vx = scale.vy = scale.vz = effect->scale;
    RotMatrixYXZ(&g_SuperNovaObjectRotation, &view);
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaObject.model = *g_SuperNovaObjectMeshes[effect->variant];
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaObject, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 118) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaBillboard(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX* view = BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);

    if (effect->variant == 0) {
        view->t[2] = 20000;
        SetTransMatrix(view);
    }
    g_SuperNovaBillboard.frames = *g_SuperNovaBillboardFrames[effect->variant];
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaBillboard, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 118) {
        effect->startFrame = EFFECT_DONE;
    }
}

//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaBaseRotation;
extern VECTOR g_SuperNovaBaseScale;
extern ModelRenderDesc g_SuperNovaBase;
extern s32* g_SuperNovaBaseMesh;
extern SVECTOR g_SuperNovaDetailRotation;
extern VECTOR g_SuperNovaDetailScale;
extern ModelRenderDesc g_SuperNovaDetail;
extern s32* g_SuperNovaDetailMesh;
extern SVECTOR g_SuperNovaCompositeRotation;
extern VECTOR g_SuperNovaCompositeScale;
extern ModelRenderDesc g_SuperNovaComposite;
extern s32* g_SuperNovaSecondMesh;
extern SVECTOR g_SuperNovaFrontRotation;
extern VECTOR g_SuperNovaFrontScale;
extern SpriteRenderDesc g_SuperNovaFront;

static inline void SetModelMatrix(SVECTOR* pos, SVECTOR* angles, VECTOR* scale) {
    MATRIX view;

    RotMatrixZYX(angles, &view);
    ScaleMatrix(&view, scale);
    view.t[0] = pos->vx;
    view.t[1] = pos->vy;
    view.t[2] = pos->vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
}

void MagicDrawSuperNovaBase(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;

    SetModelMatrix(&effect->pos, &g_SuperNovaBaseRotation, &g_SuperNovaBaseScale);
    g_SuperNovaBase.model = g_SuperNovaBaseMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaBase, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 95) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaDetail(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;

    SetModelMatrix(&effect->pos, &g_SuperNovaDetailRotation, &g_SuperNovaDetailScale);
    g_SuperNovaDetail.model = g_SuperNovaDetailMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaDetail, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 95) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaComposite(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;

    SetModelMatrix(&effect->pos, &g_SuperNovaCompositeRotation, &g_SuperNovaCompositeScale);
    g_SuperNovaComposite.model = g_SuperNovaDetailMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaComposite, g_CurrentDb->ot, 12, g_BattlePrim);
    g_SuperNovaComposite.model = g_SuperNovaSecondMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaComposite, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 48) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaFront(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    s16 level;

    RotMatrix(&g_SuperNovaFrontRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaFrontScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    level = (rsin(effect->frame * 68) * 512) >> 12;
    if (level > 128) {
        level = 128;
    }
    g_SuperNovaFront.color.r = g_SuperNovaFront.color.g = g_SuperNovaFront.color.b = level;
    g_SuperNovaFront.frameIndex = effect->variant;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaFront, &g_CurrentDb->otFront[1], 3, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 30) {
        effect->startFrame = EFFECT_DONE;
    }
}

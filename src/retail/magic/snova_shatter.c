//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaBodyRotation;
extern VECTOR g_SuperNovaBodyScale;
extern ModelRenderDesc g_SuperNovaBody;
extern s32* g_SuperNovaBodyMesh;
extern SVECTOR g_SuperNovaOuterRotation;
extern VECTOR g_SuperNovaOuterScale;
extern ModelRenderDesc g_SuperNovaOuter;
extern s32* g_SuperNovaOuterMesh;
extern SVECTOR g_SuperNovaInnerRotation;
extern VECTOR g_SuperNovaInnerScale;
extern ModelRenderDesc g_SuperNovaInner;
extern s32* g_SuperNovaInnerMesh;

void MagicDrawSuperNovaBody(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX rotation; // Unused, as in the fragment passes below.

    RotMatrixYXZ(&g_SuperNovaBodyRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaBodyScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaBody.model = g_SuperNovaBodyMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaBody, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 119) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Each layer draws its intact mesh once more before the first twenty faces move.
static inline void AdvanceLayer(SuperNovaObject* effect, s32** mesh) {
    s16 i;
    s16 step;

    if (!g_BattlePaused) {
        if (effect->frame == 30) {
            MagicSetSuperNovaFaceVelocities(*mesh, 2);
        }
        if (effect->frame >= 30 && effect->frame < 46) {
            step = effect->frame - 30;
            for (i = 0; i < 20; i++) {
                g_SuperNovaFaceAge[g_SuperNovaFaceOrder[step * 20 + i]] = 1;
            }
        }
        if (effect->frame >= 30) {
            MagicDampSuperNovaFaces();
        }
        if (++effect->frame == 90) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicBreakSuperNovaOuter(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX rotation; // Unused. Preserves the second matrix slot in the original stack frame.

    g_SuperNovaOuter.model = g_SuperNovaOuterMesh;
    RotMatrixYXZ(&g_SuperNovaOuterRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaOuterScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    if (effect->frame <= 30) {
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_BattlePrim = BattleModelAddPrims(&g_SuperNovaOuter, g_CurrentDb->ot, 12, g_BattlePrim);
    } else {
        g_BattlePrim = MagicAddSuperNovaFragments(&g_SuperNovaOuter, g_CurrentDb->ot, 12, g_BattlePrim,
                                                  g_SuperNovaFaceOffset, g_SuperNovaFaceAge, &view);
    }
    AdvanceLayer(effect, &g_SuperNovaOuterMesh);
}

void MagicBreakSuperNovaInner(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX rotation; // Unused. Preserves the second matrix slot in the original stack frame.

    g_SuperNovaInner.model = g_SuperNovaInnerMesh;
    RotMatrixYXZ(&g_SuperNovaInnerRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaInnerScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    if (effect->frame <= 30) {
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_BattlePrim = BattleModelAddPrims(&g_SuperNovaInner, g_CurrentDb->ot, 12, g_BattlePrim);
    } else {
        g_BattlePrim = MagicAddSuperNovaFragments(&g_SuperNovaInner, g_CurrentDb->ot, 12, g_BattlePrim,
                                                  g_SuperNovaFaceOffset, g_SuperNovaFaceAge, &view);
    }
    AdvanceLayer(effect, &g_SuperNovaInnerMesh);
}

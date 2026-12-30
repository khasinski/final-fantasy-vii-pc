//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern EffectSlot g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaSkyRotation;
extern VECTOR g_SuperNovaSkyScale;
extern ModelRenderDesc g_SuperNovaBackdrop;

void MagicDrawSuperNovaBackdrop(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    MATRIX view;

    RotMatrixYXZ(&g_SuperNovaSkyRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaSkyScale);
    MulMatrix0(&g_BattleWorldView.m, &view, &view);
    view.t[0] = view.t[1] = 0;
    view.t[2] = 2000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaBackdrop, g_CurrentDb->otStage, 1, g_BattlePrim);
    if (!g_BattlePaused && !g_SuperNovaSkyActive) {
        effect->startFrame = EFFECT_DONE;
    }
}

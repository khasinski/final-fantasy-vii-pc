//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaShellRotation;
extern VECTOR g_SuperNovaShellScale;
extern ModelRenderDesc g_SuperNovaShell;
extern s32* g_SuperNovaShellMesh;

// The 320 faces separate together. The other layers release 20 faces per frame.
void MagicBreakSuperNovaShell(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    s16 i;
    s16 step;

    RotMatrixYXZ(&g_SuperNovaShellRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaShellScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    g_SuperNovaShell.model = g_SuperNovaShellMesh;
    if (effect->frame <= 50) {
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_BattlePrim = BattleModelAddPrims(&g_SuperNovaShell, g_CurrentDb->ot, 12, g_BattlePrim);
    } else {
        g_BattlePrim = MagicAddSuperNovaFragments(&g_SuperNovaShell, g_CurrentDb->ot, 12, g_BattlePrim,
                                                  g_SuperNovaFaceOffset, g_SuperNovaFaceAge, &view);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 50) {
            MagicSetSuperNovaFaceVelocities(g_SuperNovaShellMesh, 2);
        }
        if (effect->frame >= 50 && effect->frame < 51) {
            step = effect->frame - 50;
            for (i = 0; i < 320; i++) {
                g_SuperNovaFaceAge[g_SuperNovaFaceOrder[step * 320 + i]] = 1;
            }
        }
        if (effect->frame >= 50) {
            MagicDampSuperNovaFaces();
        }
        if (++effect->frame == 83) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

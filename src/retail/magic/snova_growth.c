//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaGrowthRotation;
extern ModelRenderDesc g_SuperNovaGrowth;
extern s32* g_SuperNovaGrowthMesh;

void MagicDrawSuperNovaGrowth(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX local;
    MATRIX view;
    VECTOR scale;
    s32 frame = effect->frame;

    if (frame > 90) {
        frame = 90;
    }
    scale.vx = frame * 24576 / 90;
    scale.vy = frame * 24576 / 90;
    scale.vz = frame * 24576 / 90;
    RotMatrixYXZ(&effect->rotation, &local);
    RotMatrixYXZ(&g_SuperNovaGrowthRotation, &view);
    MulMatrix2(&view, &local);
    ScaleMatrix(&local, &scale);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &local, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaGrowth.model = g_SuperNovaGrowthMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaGrowth, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        // Both angle updates write all three components, including the stationary axes.
        effect->rotation.vx += 0;
        effect->rotation.vy -= 8;
        effect->rotation.vz += 0;
        g_SuperNovaGrowthRotation.vx -= 3;
        g_SuperNovaGrowthRotation.vy += 0;
        g_SuperNovaGrowthRotation.vz += 2;
        if (++effect->frame == 135) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

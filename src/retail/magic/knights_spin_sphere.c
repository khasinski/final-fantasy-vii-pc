//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern ModelRenderDesc g_MagicSpinSphere;
extern KnightRingWork* g_MagicSpinSphereWork;

// A sphere that grows, turns and fades out.
void MagicDrawSpinSphere(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 10) {
        g_MagicSpinSphere.flags = MODEL_DEPTH_CUE;
        g_MagicSpinSphere.color = 0;
    } else if ((frame -= 10) < 10) {
        g_MagicSpinSphere.flags |= MODEL_SEMI_TRANS;
        g_MagicSpinSphere.color = (frame << 12) / 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicSpinSphereWork->scale.vx = g_MagicSpinSphereWork->scale.vy = g_MagicSpinSphereWork->scale.vz =
        LERP(0, 0x2000, MagicEaseCamera((effect->frame << 12) / 20, 0x3FF));
    RotMatrixYXZ(&effect->rot, &g_MagicSpinSphereWork->mat);
    g_MagicSpinSphereWork->rot.vx = 0;
    g_MagicSpinSphereWork->rot.vy = effect->frame * 32;
    g_MagicSpinSphereWork->rot.vz = 0;
    RotMatrixYXZ(&g_MagicSpinSphereWork->rot, &g_MagicSpinSphereWork->baseMat);
    MulMatrix0(&g_MagicSpinSphereWork->mat, &g_MagicSpinSphereWork->baseMat, &g_MagicSpinSphereWork->baseMat);
    g_MagicSpinSphereWork->baseMat.t[0] = effect->pos.vx;
    g_MagicSpinSphereWork->baseMat.t[1] = effect->pos.vy;
    g_MagicSpinSphereWork->baseMat.t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, &g_MagicSpinSphereWork->baseMat, &g_MagicSpinSphereWork->baseMat);
    ScaleMatrix(&g_MagicSpinSphereWork->baseMat, &g_MagicSpinSphereWork->scale);
    SetRotMatrix(&g_MagicSpinSphereWork->baseMat);
    SetTransMatrix(&g_MagicSpinSphereWork->baseMat);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSpinSphere, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

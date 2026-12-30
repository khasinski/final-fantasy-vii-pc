//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

typedef struct {
    SVECTOR point;
    VECTOR view; // the point as the camera sees it
    VECTOR direction;
    s32 flag;
} MagicHaloWork;

extern ModelRenderDesc g_MagicHalo;
extern MATRIX g_MagicHaloMatrix;
extern MagicHaloWork* g_MagicHaloWork;

// Always a little behind the bird, as seen from the camera. Grows all the while and fades in the last ten frames.
void MagicDrawHalo(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < 50) {
        g_MagicHalo.color = 0;
    } else if ((frame -= 50) < 10) {
        g_MagicHalo.color = frame * 0x1000 / 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    frame = effect->frame;
    g_MagicHaloMatrix.m[0][0] = g_MagicHaloMatrix.m[1][1] = frame * 0x1000 / 60 + 0x800;
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    g_MagicHaloWork->point.vx = g_MagicModelPos.vx;
    g_MagicHaloWork->point.vy = g_MagicModelPos.vy - 300;
    g_MagicHaloWork->point.vz = g_MagicModelPos.vz;
    RotTrans(&g_MagicHaloWork->point, &g_MagicHaloWork->view, &g_MagicHaloWork->flag);
    VectorNormal(&g_MagicHaloWork->view, &g_MagicHaloWork->direction);
    g_MagicHaloMatrix.t[0] = (g_MagicHaloWork->direction.vx * 1000 >> 12) + g_MagicHaloWork->view.vx;
    g_MagicHaloMatrix.t[1] = (g_MagicHaloWork->direction.vy * 1000 >> 12) + g_MagicHaloWork->view.vy;
    g_MagicHaloMatrix.t[2] = (g_MagicHaloWork->direction.vz * 1000 >> 12) + g_MagicHaloWork->view.vz;
    SetRotMatrix(&g_MagicHaloMatrix);
    SetTransMatrix(&g_MagicHaloMatrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHalo, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

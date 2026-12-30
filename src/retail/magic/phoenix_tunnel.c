//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

extern ModelRenderDesc g_MagicTunnelInner;
extern ModelRenderDesc g_MagicTunnelOuter;
extern VECTOR g_MagicTunnelScale;
extern SVECTOR g_MagicTunnelAngles;
extern SVECTOR g_MagicTunnelStep;

// In the scratchpad
typedef struct {
    MATRIX local;
    MATRIX matrix;
    MATRIX tunnel; // tilted, as the camera sees it
    VECTOR step;
    SVECTOR rotation;
} MagicTunnelWork;

#define TUNNEL_WORK ((MagicTunnelWork*)PSX_SCRATCHPAD(0x000))

// Coaxial fire tunnel: the outer cylinder stays in place while four inner cylinder segments scroll forward by 1000 each
// frame, even in a pause, and wrap after their own length. Both roll slowly.
void MagicDrawTunnel(void) {
    MATRIX* local = &TUNNEL_WORK->local;
    MATRIX* matrix = &TUNNEL_WORK->matrix;
    MATRIX* tunnel = &TUNNEL_WORK->tunnel;
    VECTOR* step = &TUNNEL_WORK->step;
    SVECTOR* rotation = &TUNNEL_WORK->rotation;
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 angle;
    s32 i;

    frame = effect->frame;
    if (frame < 50) {
        g_MagicTunnelOuter.color = 0;
        g_MagicTunnelInner.color = 0;
    } else {
        frame -= 50;
        if (frame >= 15) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicTunnelInner.color = g_MagicTunnelOuter.color = frame * 0x1000 / 15;
    }
    RotMatrixYXZ(&g_MagicTunnelAngles, tunnel);
    tunnel->t[0] = 0;
    tunnel->t[1] = 0;
    tunnel->t[2] = 0;
    CompMatrix(&g_MagicView, tunnel, tunnel);
    rotation->vx = 0;
    rotation->vy = 0x800;
    angle = effect->frame;
    rotation->vz = angle << 5;
    RotMatrix(rotation, local);
    local->t[0] = effect->pos.vx;
    local->t[1] = effect->pos.vy;
    local->t[2] = effect->pos.vz;
    ScaleMatrix(local, &g_MagicTunnelScale);
    CompMatrix(tunnel, local, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    ApplyRotMatrix(&g_MagicTunnelStep, step);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnelInner, &g_CurrentDb->ot[682], 0, g_MagicPrimBuffer);
    for (i = 1; i < 4; i++) {
        matrix->t[0] += step->vx;
        matrix->t[1] += step->vy;
        matrix->t[2] += step->vz;
        SetTransMatrix(matrix);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnelInner, &g_CurrentDb->ot[682], 0, g_MagicPrimBuffer);
    }
    angle = effect->frame;
    rotation->vz = angle << 5;
    RotMatrix(rotation, local);
    local->t[0] = effect->velocity.vx;
    local->t[1] = effect->velocity.vy;
    local->t[2] = effect->velocity.vz;
    ScaleMatrix(local, &g_MagicTunnelScale);
    CompMatrix(tunnel, local, local);
    SetRotMatrix(local);
    SetTransMatrix(local);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnelOuter, &g_CurrentDb->ot[682], 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
    effect->pos.vz += 1000;
    if (effect->pos.vz >= 15000) {
        effect->pos.vz -= 9216;
    }
}

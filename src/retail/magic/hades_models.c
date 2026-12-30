#include "hades.h"

// Simpler variants of MagicUpdateDisc and MagicUpdatePillar that nothing starts. This one scales a matrix that
// it never sets or uses.
void MagicDrawDisc(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    HadesModelEffect* slot = &CURRENT_EFFECT->model;
    HadesDrawCtx* ctx = SCRATCHPAD;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &g_MagicDiscMat);
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&mat, &scale);

    ctx->model = g_MagicDiscModel;
    ctx->otShift = 12;
    ctx->ot = g_CurrentDb->ot;
    ctx->prim = g_BattlePrim;
    g_BattlePrim = MagicDrawDiscModel(ctx, (slot->frame + 1) << 6);

    if (slot->frame >= 90) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

void MagicDrawPillar(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    HadesModelEffect* slot = &CURRENT_EFFECT->model;
    HadesDrawCtx* ctx = SCRATCHPAD;

    rot.vx = 0;
    rot.vy = 0;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = slot->x;
    mat.t[1] = slot->y;
    mat.t[2] = slot->z;
    scale.vx = scale.vy = scale.vz = 0x1000;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_BattleWorldView.m, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    ctx->model = g_MagicPillarModel;
    ctx->otShift = 12;
    ctx->ot = g_CurrentDb->ot;
    ctx->prim = g_BattlePrim;
    g_BattlePrim = MagicDrawPillarModel(ctx, slot->floor);

    if (slot->frame >= 40) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (slot->frame < 16) {
            slot->y += slot->speed;
            slot->floor -= slot->speed;
        }
        slot->frame++;
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"

#ifndef RAY_DRAW
#define RAY_DRAW MagicDrawMainBeam
#define RAY_MODEL g_MagicBeamModel
#define RAY_WIDTH 0x800
#define RAY_FRAMES 10 // before it gets thinner
#endif

#define RAY_WORK ((MatrixScaleWork*)PSX_SCRATCHPAD(0x000)) // scale: then the direction to the ray

void RAY_DRAW(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    MATRIX* mat = &RAY_WORK->matrix;
    VECTOR* scale = &RAY_WORK->scale;
    s32 frame = effect->frame;

    if (frame < RAY_FRAMES) {
        scale->vx = scale->vz = RAY_WIDTH;
        scale->vy = 0x800;
    } else {
        frame -= RAY_FRAMES;
        if (frame < 5) {
            scale->vy = 0x800;
            scale->vx = scale->vz = -(frame * RAY_WIDTH) / 5 + RAY_WIDTH;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    RotMatrixYXZ(&effect->rot, mat);
    mat->t[0] = effect->pos.vx;
    mat->t[1] = effect->pos.vy;
    mat->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, mat, mat);
    BattleMatrixBillboardY(mat);
    ScaleMatrix(mat, scale);
    VectorNormal((VECTOR*)&mat->t[0], scale);
    mat->t[0] -= (effect->depthBias * scale->vx) >> 12;
    mat->t[1] -= (effect->depthBias * scale->vy) >> 12;
    mat->t[2] -= (effect->depthBias * scale->vz) >> 12;
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_MagicPrimBuffer = BattleModelAddPrims(&RAY_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

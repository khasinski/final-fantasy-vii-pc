//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"
#include "effect_prims.h"

#define DEBRIS_WORK ((MatrixTurnWork*)PSX_SCRATCHPAD(0x000))

// A piece that flies away from the impact. Its slot holds the speed in rot and the turn in one frame in scale (X) and
// depthBias (Y).
void MagicDrawBeamDebris(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    MATRIX* mat = &DEBRIS_WORK->matrix;
    SVECTOR* rot = &DEBRIS_WORK->rotation;
    s32 frame = effect->frame;

    if (frame < 10) {
        PRIM_WORD(g_MagicDebrisDesc.color) = FT4_GREY;
    } else {
        frame -= 10;
        if (frame < 5) {
            g_MagicDebrisDesc.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
            g_MagicDebrisDesc.color.r = g_MagicDebrisDesc.color.g = g_MagicDebrisDesc.color.b =
                (-(frame << 7)) / 5 + 0x80;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    rot->vx = effect->frame * effect->scale;
    rot->vy = effect->frame * effect->depthBias;
    rot->vz = 0;
    RotMatrixYXZ(rot, mat);
    mat->t[0] = effect->pos.vx;
    mat->t[1] = effect->pos.vy;
    mat->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, mat, mat);
    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDebrisDesc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->rot.vx;
        effect->pos.vy += effect->rot.vy;
        effect->pos.vz += effect->rot.vz;
        effect->rot.vx = (effect->rot.vx * 15) >> 4;
        effect->rot.vy = ((effect->rot.vy * 15) >> 4) + 60;
        effect->rot.vz = (effect->rot.vz * 15) >> 4;
    }
}

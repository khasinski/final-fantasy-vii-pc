//! PSYQ=3.3 CC1=2.6.3
#include "reazer.h"

// Adds the four sides between the last two rings of corners.
void MagicAddTube(MagicTubeWork* work, s32 step, s32 steps, s32 reverse) {
    POLY_G4* poly;
    u32 near; // the colour at the last ring
    u32 far;  // ... and at the one before it
    s32 otz;
    s32 i;

    if (reverse) {
        near = work->lastColor.word;
        far = work->color.word;
    } else {
        SetFarColor(0x68, 0x28, 0x28);
        DpqColor(&work->base.rgb, (0x1000 / steps) * step, &work->color.rgb);
        near = work->color.word;
        far = work->lastColor.word;
    }
    otz = (work->lastOtz + work->otz) >> 3;
    poly = g_MagicPrimBuffer;
    for (i = 0; i < 4; i++) {
        PRIM_WORD(poly->x0) = work->screen[i];
        PRIM_WORD(poly->x1) = work->screen[(i + 1) & 3];
        PRIM_WORD(poly->x2) = work->lastScreen[i];
        PRIM_WORD(poly->x3) = work->lastScreen[(i + 1) & 3];
        PRIM_WORD(poly->r0) = near;
        PRIM_WORD(poly->r1) = near;
        PRIM_WORD(poly->r2) = far;
        PRIM_WORD(poly->r3) = far;
        setlen(poly, 8);
        poly->code = PRIM_POLY_G4 | PRIM_TRANS;
        addPrim(&g_CurrentDb->ot[otz], poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}

#define TUBE_SET_MATRIX(matrix)                                                                                        \
    SetRotMatrix(matrix);                                                                                              \
    SetTransMatrix(matrix)
#include "matra_tube.h"

// Draws a square across the start of the tube. Nothing calls it.
void MagicDrawTubeEnd(MagicTubeWork* work, s16 radius) {
    POLY_G4* poly;

    work->direction.vx = work->to.vx - work->from.vx;
    work->direction.vy = work->to.vy - work->from.vy;
    work->direction.vz = work->to.vz - work->from.vz;
    VectorNormal(&work->direction, &work->direction);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &work->direction, &work->axis), &work->matrix,
                         &work->axis);
    work->corners[0].vx = 0;
    work->corners[0].vy = -radius;
    work->corners[0].vz = 0;
    work->corners[1].vx = radius;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    work->corners[2].vx = -radius;
    work->corners[2].vy = 0;
    work->corners[2].vz = 0;
    work->corners[3].vx = 0;
    work->corners[3].vy = radius;
    work->corners[3].vz = 0;
    ApplyMatrixSV(&work->matrix, &work->corners[0], &work->corners[0]);
    ApplyMatrixSV(&work->matrix, &work->corners[1], &work->corners[1]);
    ApplyMatrixSV(&work->matrix, &work->corners[2], &work->corners[2]);
    ApplyMatrixSV(&work->matrix, &work->corners[3], &work->corners[3]);
    work->corners[0].vx += work->from.vx;
    work->corners[0].vy += work->from.vy;
    work->corners[0].vz += work->from.vz;
    work->corners[1].vx += work->from.vx;
    work->corners[1].vy += work->from.vy;
    work->corners[1].vz += work->from.vz;
    work->corners[2].vx += work->from.vx;
    work->corners[2].vy += work->from.vy;
    work->corners[2].vz += work->from.vz;
    work->corners[3].vx += work->from.vx;
    work->corners[3].vy += work->from.vy;
    work->corners[3].vz += work->from.vz;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    poly = g_MagicPrimBuffer;
    work->otz = RotAverage4(&work->corners[0], &work->corners[1], &work->corners[2], &work->corners[3], (s32*)&poly->x0,
                            (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, &work->p, &work->flag);
    PRIM_WORD(poly->r0) = 0x686868;
    PRIM_WORD(poly->r1) = 0x686868;
    PRIM_WORD(poly->r2) = 0x686868;
    PRIM_WORD(poly->r3) = 0x686868;
    setlen(poly, 8);
    poly->code = PRIM_POLY_G4 | PRIM_TRANS;
    addPrim(&g_CurrentDb->ot[work->otz >> 2], poly);
    poly++;
    g_MagicPrimBuffer = poly;
}

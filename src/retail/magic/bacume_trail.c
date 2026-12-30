//! PSYQ=3.3 CC1=2.6.3
#include "bacume.h"

#define TRAIL_FRAMES 8

// A vertical quad that gets taller and darker, its older side more so.
void MagicDrawTrail(MagicTrailPiece* trail) {
    SVECTOR quad[4];
    s32 p;
    s32 flag;
    POLY_G4* prim;
    s32 fromHeight = (trail->frame + 1) * 30 + 30;
    s32 toHeight = trail->frame * 30 + 30;
    s32 color = G4_CODE_TRANS;
    s32 otz;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    quad[0].vx = trail->from.vx;
    quad[0].vy = trail->from.vy - fromHeight;
    quad[0].vz = trail->from.vz;
    quad[1].vx = trail->to.vx;
    quad[1].vy = trail->to.vy - toHeight;
    quad[1].vz = trail->to.vz;
    quad[2].vx = trail->from.vx;
    quad[2].vy = fromHeight + trail->from.vy;
    quad[2].vz = trail->from.vz;
    quad[3].vx = trail->to.vx;
    quad[3].vy = toHeight + trail->to.vy;
    quad[3].vz = trail->to.vz;
    prim = g_MagicPrimBuffer;
    otz = RotAverage4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &p, &flag);
    if (otz > 0) {
        color += (TRAIL_FRAMES - trail->frame) * 0x101010;
        setlen(prim, 8);
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r2) = color - 0x101010;
        PRIM_WORD(prim->r1) = PRIM_WORD(prim->r3) = color;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_MagicPrimBuffer = prim + 1;
    }
    if (!g_BattlePaused) {
        if (++trail->frame == TRAIL_FRAMES) {
            trail->active = 0;
        }
    }
}

// Returns how many there were, with those that ended now.
s32 MagicDrawTrails(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < TRAIL_COUNT; i++) {
        if (g_MagicTrails[i].active) {
            MagicDrawTrail(&g_MagicTrails[i]);
            count++;
        }
    }
    return count;
}

// Takes a free trail, or returns NULL when all are in use.
MagicTrailPiece* MagicAddTrail(void) {
    s32 i;

    for (i = 0; i < TRAIL_COUNT; i++) {
        if (!g_MagicTrails[i].active) {
            g_MagicTrails[i].active = 1;
            return &g_MagicTrails[i];
        }
    }
    return NULL;
}

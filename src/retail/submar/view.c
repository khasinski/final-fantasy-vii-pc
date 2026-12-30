//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

typedef struct {
    /* 0x0 */ SVECTOR rot;
    /* 0x8 */ VECTOR pos;
} ViewWork;

#define VIEW_WORK ((ViewWork*)PSX_SCRATCHPAD(0x000))

// Makes the matrix of the camera from the place and the heading of the submarine and leaves it in the GTE.
void SubUpdateView(void) {
    VIEW_WORK->rot.vx = -g_SubPlayer.camRot.vx - g_SubPlayer.camTilt.vx;
    if (!g_SubPlayer.camFixed) {
        VIEW_WORK->rot.vx -= g_SubPlayer.heading.vx;
    }
    VIEW_WORK->rot.vy = -g_SubPlayer.heading.vy - g_SubPlayer.camRot.vy - g_SubPlayer.camTilt.vy;
    VIEW_WORK->rot.vz = -g_SubPlayer.heading.vz - g_SubPlayer.camRot.vz - g_SubPlayer.camTilt.vz;
    SubRotMatrix(&VIEW_WORK->rot, &g_SubViewMatrix);

    VIEW_WORK->pos.vx = g_SubPlayer.pos.vx >> 12;
    VIEW_WORK->pos.vy = g_SubPlayer.pos.vy >> 12;
    VIEW_WORK->pos.vz = g_SubPlayer.pos.vz >> 12;
    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_ldlvl(&VIEW_WORK->pos);
    gte_rtir();
    gte_stlvnl(&VIEW_WORK->pos);
    g_SubViewMatrix.t[0] = -VIEW_WORK->pos.vx;
    g_SubViewMatrix.t[1] = -VIEW_WORK->pos.vy;
    g_SubViewMatrix.t[2] = -VIEW_WORK->pos.vz + g_SubPlayer.camDist;
    gte_SetTransMatrix(&g_SubViewMatrix);
}

// Makes a rotation matrix from three angles with the table of sines and cosines of the executable.
void SubRotMatrix(SVECTOR* rot, MATRIX* mat) {
    {
        u32 entry;
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(rot->vx);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        gte_ctc2(SUB_ONE, 0);
        gte_ctc2(0, 1);
        entry = (-sine << 16) | cosine;
        gte_ctc2(entry, 2);
        entry = sine << 16;
        gte_ctc2(entry, 3);
        gte_ctc2(cosine, 4);
    }
    {
        u32 entry;
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(rot->vy);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        entry = -sine;
        gte_mtc2(cosine, 0);
        gte_mtc2(entry, 1);
        gte_rtv0();
        gte_mtc2(SUB_ONE << 16, 2);
        gte_mtc2(0, 3);
        gte_mtc2(sine, 4);
        gte_mtc2(cosine, 5);
        gte_rtnext(GTE_RTV1, 0, 1);
        gte_rtnext(GTE_RTV2, 2, 3);
        gte_rtnext(GTE_NO_NEXT, 4, 5);
    }
    {
        u32 entry;
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(rot->vz);
        cosine = entry >> 16;
        sine = entry & 0xFFFF;
        entry = (-sine << 16) | cosine;
        gte_ctc2(entry, 0);
        entry = sine << 16;
        gte_ctc2(entry, 1);
        gte_ctc2(cosine, 2);
        gte_ctc2(0, 3);
        gte_ctc2(SUB_ONE, 4);
        gte_rtv0();
        gte_rtstore(GTE_RTV1, mat, 0, 6, 12);
        gte_rtstore(GTE_RTV2, mat, 2, 8, 14);
        gte_rtstore(GTE_NO_NEXT, mat, 4, 10, 16);
    }
}

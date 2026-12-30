//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"
#include "gte.h"

// Makes the matrix of a model from its three angles and the view. Nothing in the module calls it.
void SubRotInView(SVECTOR* rot, MATRIX* mat) {
    u32 entry;
    s32 value;
    s32 low;
    s32 sine;
    s32 cosine;
    s32 sineZ;
    u32 cosineZ;
    s32 cosineY;

    entry = SUB_SINCOS(rot->vx);
    cosine = entry >> 16;
    sine = entry & 0xFFFF;
    gte_ctc2(SUB_ONE, 0);
    gte_ctc2(0, 1);
    value = (-sine << 16) | cosine;
    gte_ctc2(value, 2);
    value = sine << 16;
    gte_ctc2(value, 3);
    gte_ctc2(cosine, 4);

    entry = SUB_SINCOS(rot->vz);
    cosineZ = entry >> 16;
    sineZ = entry & 0xFFFF;
    value = cosineZ | (sineZ << 16);
    gte_mtc2(value, 0);
    gte_mtc2(0, 1);
    sineZ = -sineZ;
    cosine = cosineZ << 16;
    low = sineZ & 0xFFFF;
    value = cosine | low;
    gte_mtc2(value, 2);
    gte_mtc2(0, 3);
    gte_mtc2(0, 4);
    gte_mtc2(SUB_ONE, 5);
    gte_rtv0();
    gte_rtnext(GTE_RTV1, 0, 1);
    gte_rtnext(GTE_RTV2, 2, 3);
    gte_rtnext(GTE_NO_NEXT, 4, 5);

    entry = SUB_SINCOS(rot->vy);
    sine = entry & 0xFFFF;
    cosineY = entry >> 16;
    gte_ctc2(cosineY, 0);
    gte_ctc2(sine, 1);
    gte_ctc2(SUB_ONE, 2);
    sine = -sine;
    low = sine & 0xFFFF;
    gte_ctc2(low, 3);
    gte_ctc2(cosineY, 4);
    gte_rtv0();
    gte_rtnext(GTE_RTV1, 0, 1);
    gte_rtnext(GTE_RTV2, 2, 3);
    gte_rtnext(GTE_NO_NEXT, 4, 5);

    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_rtv0();
    gte_rtstore(GTE_RTV1, mat, 0, 6, 12);
    gte_rtstore(GTE_RTV2, mat, 2, 8, 14);
    gte_rtstore(GTE_NO_NEXT, mat, 4, 10, 16);
}

typedef struct {
    /* 0x00 */ MATRIX mat;
    /* 0x20 */ OT_TYPE* ot;
    /* 0x24 */ SVECTOR* points;
    /* 0x28 */ u32* faces;
    /* 0x2C */ SubFaceColors* colors;
    /* 0x30 */ s32 count;
    /* 0x34 */ u32 code;
} ModelWork;

#define MODEL_WORK ((ModelWork*)PSX_SCRATCHPAD(0x000))

#define gte_ldpoint(point, xy, z)                                                                  \
    pointY = (point)->vy;                                                                          \
    pointZ = (point)->vz;                                                                          \
    pointXy = (u16)(point)->vx | (pointY << 16);                                                   \
    gte_mtc2(pointXy, xy);                                                                         \
    gte_mtc2(pointZ, z)

// A corner of a face, whose number is the low byte. Written as a sum, because the original has the number before the
// address of the points.
#define FACE_POINT(points, number) (&((SVECTOR*)(points))[(number) & 0xFF])

// Draws a model at g_SubDrawPos with the rotation of g_SubDrawRot and returns the end of its triangles.
POLY_G3* SubDrawModel(POLY_G3* poly, SubModel* model) {
    ModelWork* work = MODEL_WORK;
    s32 i;
    s32 pointY;
    s32 pointZ;
    u32 pointXy;

    {
        u32 entry;
        s32 sine;
        s32 cosine;

        entry = SUB_SINCOS(g_SubDrawRot.vx);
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

        entry = SUB_SINCOS(g_SubDrawRot.vz);
        sine = entry & 0xFFFF;
        cosine = entry >> 16;
        entry = cosine | (sine << 16);
        gte_mtc2(entry, 0);
        gte_mtc2(0, 1);
        sine = -sine;
        cosine <<= 16;
        sine &= 0xFFFF;
        entry = cosine | sine;
        gte_mtc2(entry, 2);
        gte_mtc2(0, 3);
        gte_mtc2(0, 4);
        gte_mtc2(SUB_ONE, 5);
        gte_rtv0();
        gte_rtnext(GTE_RTV1, 0, 1);
        gte_rtnext(GTE_RTV2, 2, 3);
        gte_rtnext(GTE_NO_NEXT, 4, 5);
    }
    {
        u32 entry;
        s32 sine;

        entry = SUB_SINCOS(g_SubDrawRot.vy);
        sine = entry & 0xFFFF;
        entry >>= 16;
        gte_ctc2(entry, 0);
        gte_ctc2(sine, 1);
        gte_ctc2(SUB_ONE, 2);
        sine = -sine;
        sine &= 0xFFFF;
        gte_ctc2(sine, 3);
        gte_ctc2(entry, 4);
        gte_rtv0();
        gte_rtnext(GTE_RTV1, 0, 1);
        gte_rtnext(GTE_RTV2, 2, 3);
        gte_rtnext(GTE_NO_NEXT, 4, 5);
    }
    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_rtv0();
    gte_rtcolumn(GTE_RTV1, work->mat, 0);
    gte_rtcolumn(GTE_RTV2, work->mat, 1);
    gte_rtcolumn(GTE_NO_NEXT, work->mat, 2);
    gte_SetTransMatrix(&g_SubViewMatrix);
    gte_ldv0(&g_SubDrawPos);
    gte_rtv0tr();
    gte_SetRotMatrix(&work->mat);
    gte_macplace();

    {
        s32 buffer = g_SubBuffer;
        OT_TYPE* ots = g_SubOt[0];

        work->ot = ots + buffer * SUB_OT_LENGTH;
    }
    work->points = model->points;
    work->faces = model->faces;
    work->colors = model->colors;
    {
        s32 count = model->count;

        work->code = SUB_CODE_POLY_G3;
        work->count = count;
    }
    {
        u32 face = work->faces[0];

        gte_ldpoint(FACE_POINT(work->points, face), 0, 1);
        gte_ldpoint(FACE_POINT(work->points, face >> 8), 2, 3);
        gte_ldpoint(FACE_POINT(work->points, face >> 16), 4, 5);
        gte_nop();
    }
    i = 1;
    do {
        s32 flag;
        s32 side;

        gte_rtpt_b();
        {
            // The next face is loaded while this one is finished.
            u32 face = work->faces[i + 1 < work->count ? i : 0]; // there is none behind the last
            SVECTOR* point0 = FACE_POINT(work->points, face);
            SVECTOR* point1 = FACE_POINT(work->points, face >> 8);
            SVECTOR* point2 = FACE_POINT(work->points, face >> 16);
            u32 xy0;
            u32 xy1;
            u32 xy2;
            s32 z0;
            s32 z1;
            s32 z2;

            xy0 = (u16)point0->vx;
            xy1 = (u16)point1->vx;
            xy2 = (u16)point2->vx;
            xy0 |= point0->vy << 16;
            xy1 |= point1->vy << 16;
            xy2 |= point2->vy << 16;
            z0 = point0->vz;
            z1 = point1->vz;
            z2 = point2->vz;
            gte_readflag_b(flag);
            gte_nclip_b();
            gte_mtc2(xy0, 0);
            gte_mtc2(z0, 1);
            gte_mtc2(xy1, 2);
            gte_mtc2(z1, 3);
            gte_mtc2(xy2, 4);
            gte_mtc2(z2, 5);
        }
        if (flag >= 0) {
            gte_readopz(side);
            if (side > 0) {
                SubFaceColors* colors;
                u32 color0;
                u32 color1;
                s32 otz;

                gte_avsz3_b();
                colors = &work->colors[i - 1];
                color0 = work->code | colors->color[0];
                color1 = colors->color[1];
                WORD(poly->r0) = color0;
                color0 = colors->color[2];
                WORD(poly->r1) = color1;
                WORD(poly->r2) = color0;
                gte_mfc2(otz, 7);
                gte_stline0(poly);
                if (otz < SUB_OT_LENGTH) {
                    OT_TYPE* entry;

                    gte_stpoly12(poly);
                    entry = &work->ot[otz];
                    SUB_LINK(entry, poly, POLY_G3);
                    poly++;
                }
            }
        }
        i++;
    } while (i < work->count);
    return poly;
}

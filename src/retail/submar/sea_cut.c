//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "sea.h"

#ifndef RETAIL_JP // JP splits the triangles, see sea_split.c
// The errors of a projection that rule a triangle out: all but those of the depth (bit 18), the division
// (17) and the depth cueing (12), which come from points that are too near and are left to the cut.
#define SEA_FLAG_ERRORS 0x7FF9EFFF

// A colour without the byte that a primitive has for its command.
#define SEA_RGB(color) (((color) << 8) >> 8)

// Draws a triangle of the floor. What is nearer than SeaWork.near is cut off.
void SubSeaTriangle(SeaPoint* p0, SeaPoint* p1, SeaPoint* p2) {
    SeaWork* work;
    POLY_G3* poly;
    u32 color0;
    u32 color1;
    s32 flag;
    s32 z2;
    s32 z1;
    s32 z0;
    s32 far;
    u32 cut;
    s32 side;

    gte_ldv0(p0);
    gte_ldv1(p1);
    gte_ldv2(p2);
    work = SEA_WORK;
    gte_rtpt_b();
    poly = work->poly;
    color0 = work->code | p0->color;
    color1 = p1->color;
    WORD(poly->r0) = color0;
    color0 = p2->color;
    WORD(poly->r1) = color1;
    WORD(poly->r2) = color0;
    gte_readflag_b(flag);
    gte_readsz_b(z0, z1, z2);
    gte_nclip_b();
    if (flag < 0 && (flag & SEA_FLAG_ERRORS)) {
        return;
    }
    cut = z0 < work->near;
    if (z1 < work->near) {
        cut |= 2;
    }
    if (z2 < work->near) {
        cut |= 4;
    }
    if (cut == 7) {
        return;
    }
    far = z0;
    MAX_DEPTH(far, z1, z2);
    far >>= 2;
    work->otz = far;
    if (far >= SUB_OT_LENGTH) {
        return;
    }
    work->cut = cut;
    switch (cut) {
    case 3:
    case 4:
        work->depth[0] = z2;
        work->depth[1] = z0;
        work->depth[2] = z1;
        break;
    case 2:
    case 5:
        work->depth[0] = z1;
        work->depth[1] = z2;
        work->depth[2] = z0;
        break;
    case 1:
    case 6:
        work->depth[0] = z0;
        work->depth[1] = z1;
        work->depth[2] = z2;
        break;
    case 0:
        break;
    case 7: // never, see above, but without this and the one below the code differs
        return;
    }
    gte_readopz(side);
    if (side <= 0) {
        return;
    }
    switch (work->cut) {
    case 0: {
        POLY_G3* poly = work->poly;
        s32 xy0;
        s32 xy1;
        s32 xy2;
        OT_TYPE* entry;

        gte_readsxy_b(xy0, xy1, xy2);
        WORD(poly->x0) = xy0;
        WORD(poly->x1) = xy1;
        WORD(poly->x2) = xy2;
        entry = &work->ot[work->otz];
        ADD_POLY(entry, poly);
        break;
    }
    case 1:
        SubSeaCutOne(p0, p1, p2);
        break;
    case 2:
        SubSeaCutOne(p1, p2, p0);
        break;
    case 3:
        SubSeaCutTwo(p2, p0, p1);
        break;
    case 4:
        SubSeaCutOne(p2, p0, p1);
        break;
    case 5:
        SubSeaCutTwo(p1, p2, p0);
        break;
    case 6:
        SubSeaCutTwo(p0, p1, p2);
        break;
    case 7:
        break;
    }
}

// The place of a cut between two points. The GTE has the part of the way in IR0, 0x1000 is all of it.
#define CUT_EDGE(from, to)                                                                         \
    x = to->x;                                                                                     \
    y = to->y;                                                                                     \
    z = to->z;                                                                                     \
    fromX = from->x;                                                                               \
    fromY = from->y;                                                                               \
    fromZ = from->z;                                                                               \
    x -= fromX;                                                                                    \
    y -= fromY;                                                                                    \
    z -= fromZ;                                                                                    \
    gte_ldir(x, y, z);                                                                             \
    gte_gpf12()

#define END_CUT_EDGE()                                                                             \
    gte_readir(x, y, z);                                                                           \
    x += fromX;                                                                                    \
    y += fromY;                                                                                    \
    z += fromZ

// The colour that the depth cueing mixes others with.
#define SET_FAR_COLOR(color)                                                                       \
    x = ((color) & 0xFF) << 4;                                                                     \
    y = ((color) >> 4) & 0xFF0;                                                                    \
    z = ((color) >> 12) & 0xFF0;                                                                   \
    gte_ldfcdir(x, y, z)

// The same with one variable for the parts; it changes "color".
#define SET_FAR_COLOR_ONE(color, value)                                                            \
    value = ((color) & 0xFF) << 4;                                                                 \
    gte_ctc2(value, 21);                                                                           \
    value = ((color) >> 4) & 0xFF0;                                                                \
    gte_ctc2(value, 22);                                                                           \
    color >>= 12;                                                                                  \
    value = (color) & 0xFF0;                                                                       \
    gte_ctc2(value, 23)

// Two points are too near: a smaller triangle is left.
void SubSeaCutTwo(SeaPoint* in, SeaPoint* out0, SeaPoint* out1) {
    s32 whole;
    s32 part;
    s32 z0;
    s32 x; // x, y and z: the place of a cut, then parts of colours; y and z also whole colours, y a place on the screen
    s32 y;
    s32 z;
    u32 color0;

    z0 = SEA_WORK->depth[0];
    whole = (z0 - SEA_WORK->near) << 12;
    part = whole / (z0 - SEA_WORK->depth[1]);
    if ((u32)part > SUB_ONE) {
        return;
    }
    gte_lddp(part);
    {
        s32 fromX;
        s32 fromY;
        s32 fromZ;
        u32 color;

        CUT_EDGE(in, out0);
        END_CUT_EDGE();
        x = (y << 16) | (x & 0xFFFF);
        gte_mtc2(x, 2);
        gte_mtc2(z, 3);
        color0 = out0->color;
        SET_FAR_COLOR(color0);
        color = in->color;
        gte_mtc2(color, 6);
        gte_dpcs();
        gte_mfc2(color0, 22);
        SEA_WORK->mixed[0] = color0;
    }
    part = whole / (z0 - SEA_WORK->depth[2]);
    if ((u32)part > SUB_ONE) {
        return;
    }
    gte_lddp(part);
    {
        POLY_G3* poly;
        s32 xy1;
        s32 xy2;
        OT_TYPE* entry;
        s32 fromX;
        s32 fromY;
        s32 fromZ;
        u32 color;

        CUT_EDGE(in, out1);
        END_CUT_EDGE();
        x = (y << 16) | (x & 0xFFFF);
        gte_mtc2(x, 4);
        gte_mtc2(z, 5);
        // The cast makes the shifts unsigned; with a variable of its own for the colour the registers differ.
        z = out1->color;
        SET_FAR_COLOR((u32)z);
        color = in->color;
        gte_mtc2(color, 6);
        gte_dpcs();
        gte_ldv0(in);
        gte_readrgb(z);
        SEA_WORK->mixed[1] = z;
        gte_rtpt_b();
        poly = SEA_WORK->poly;
        y = SEA_WORK->code | in->color;
        WORD(poly->r0) = y;
        WORD(poly->r1) = color0;
        WORD(poly->r2) = z;
        gte_readsxy_b(y, xy1, xy2);
        WORD(poly->x0) = y;
        WORD(poly->x1) = xy1;
        WORD(poly->x2) = xy2;
        entry = &SEA_WORK->ot[SEA_WORK->otz];
        SUB_LINK(entry, poly, POLY_G3);
        poly++;
        SEA_WORK->poly = poly;
    }
}

// One point is too near: two triangles are left.
void SubSeaCutOne(SeaPoint* out, SeaPoint* in0, SeaPoint* in1) {
    POLY_G3* poly;
    s32 part0;
    s32 part1;
    u32 color;
    OT_TYPE* entry;

    part0 = ((SEA_WORK->depth[1] - SEA_WORK->near) << 12) / (SEA_WORK->depth[1] - SEA_WORK->depth[0]);
    if ((u32)part0 > SUB_ONE) {
        return;
    }
    gte_lddp(part0);
    SEA_WORK->part = part0;
    {
        s32 x;
        s32 y;
        s32 z;
        s32 fromX;
        s32 fromY;
        s32 fromZ;

        CUT_EDGE(in0, out);
        gte_ldv1(in0);
        gte_ldv2(in1);
        END_CUT_EDGE();
        x = (x & 0xFFFF) | (y << 16);
        gte_mtc2(x, 0);
        gte_mtc2(z, 1);
        gte_rtpt();
    }
    poly = SEA_WORK->poly;
    {
        s32 xy0;
        s32 xy1;
        s32 xy2;
        u32 value;

        color = out->color;
        SET_FAR_COLOR_ONE(color, value);
        gte_readsxy_b(xy0, xy1, xy2);
        WORD(poly->x0) = xy0;
        WORD(poly->x1) = xy1;
        WORD(poly->x2) = xy2;
        value = in0->color;
        gte_mtc2(value, 6);
        WORD(poly->r1) = value;
        value = SEA_WORK->part;
        gte_lddp(value);
        gte_dpcs();
        value = in1->color;
        WORD(poly->r2) = value;
        gte_mfc2(SEA_WORK->edgeColor, 22);
        WORD(poly->r0) = SEA_WORK->code | SEA_RGB(SEA_WORK->edgeColor);
    }
    entry = &SEA_WORK->ot[SEA_WORK->otz];
    SUB_LINK(entry, poly, POLY_G3);
    poly++;
    SEA_WORK->poly = poly;

    part1 = ((SEA_WORK->depth[2] - SEA_WORK->near) << 12) / (SEA_WORK->depth[2] - SEA_WORK->depth[0]);
    if ((u32)part1 > SUB_ONE) {
        return;
    }
    gte_lddp(part1);
    SEA_WORK->part = part1;
    {
        s32 x;
        s32 y;
        s32 z;
        s32 fromX;
        s32 fromY;
        s32 fromZ;

        CUT_EDGE(in1, out);
        END_CUT_EDGE();
        x = (x & 0xFFFF) | (y << 16);
        gte_mtc2(x, 4);
        gte_mtc2(z, 5);
        gte_ldv1(in1);
        gte_rtpt();
    }
    {
        s32 xy0;
        s32 xy1;
        s32 xy2;
        u32 value;

        color = out->color;
        SET_FAR_COLOR_ONE(color, value);
        gte_readsxy_b(xy0, xy1, xy2);
        WORD(poly->x0) = xy0;
        WORD(poly->x1) = xy1;
        WORD(poly->x2) = xy2;
        color = in1->color;
        gte_mtc2(color, 6);
        WORD(poly->r1) = color;
        value = SEA_WORK->part;
        gte_lddp(value);
        gte_dpcs();
        color = SEA_WORK->edgeColor;
        // SEA_RGB in steps; in one expression the code differs.
        color <<= 8;
        color >>= 8;
        WORD(poly->r0) = SEA_WORK->code | color;
        gte_readrgb(color);
        WORD(poly->r2) = color;
    }
    entry = &SEA_WORK->ot[SEA_WORK->otz];
    SUB_LINK(entry, poly, POLY_G3);
    SEA_WORK->poly = poly + 1;
}
#endif

//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

// SubDrawSeaFloor matches with a temporary exception: the halfword loads of loads.h, which says why, and
// docs/submar-exceptions.md. The closest form without it is nonmatching/retail/submar/sea_draw.c.

#include "sea.h"
#include "loads.h"

// How the sea is drawn: SubMapCell has a depth for each square of the map. The net has a point in the middle of each
// square, so four neighbours make a square of the net. The function goes over the rows from high Z to low, and in a row
// from left to right, with the four points in the scratchpad:
//
//     points[0] --- points[1]     the row before (its depths are in SeaWork.depths)
//         |       /     |
//     points[2] --- points[3]     this row (its depths come from the map)
//
// Every square gives a line over the points 2, 0 and 1; its other two sides come with its neighbours. The squares in
// the window around viewPos (g_SubWindowX and g_SubWindowZ) are also filled, by the triangles 0 1 2 and 1 3 2,
// with colours by the depth of the points.
//
// A triangle that the GTE cannot project, because a point is too near or too far out, is divided. The later versions
// cut off what is too near (SubSeaTriangle, which draws the second triangle in any case); JP splits the triangle into
// smaller ones (SubSeaSplit, sea_split.c) and draws both whole triangles here.

// The points of the first row and column, in the middle of the squares at the border.
#define SEA_EDGE (SUB_SEA_HALF - SUB_CELL_SIZE / 2)
#define SEA_BLEND (SUB_SEMI_TRANS << 24) // the bit for half transparent in the command of a primitive

// A point of SeaWork.
#define gte_ldpoint(reg0, reg1, work, p)                                                           \
    gte_lwc2(reg0, work, OFFSET_OF(SeaWork, points[p]));                                           \
    gte_lwc2(reg1, work, OFFSET_OF(SeaWork, points[p]) + 4)
// Three points of SeaWork for the next command. With the numbers in place of pointers cc1 keeps no register for them.
#define gte_ldpoints(work, p0, p1, p2)                                                             \
    gte_ldpoint(0, 1, work, p0);                                                                   \
    gte_ldpoint(2, 3, work, p1);                                                                   \
    gte_ldpoint(4, 5, work, p2)

// Keeps the number of a square in the map.
#define CLAMP_SQUARE(square, last)                                                                 \
    if ((square) >= SUB_MAP_SIDE) {                                                                \
        (square) = (last);                                                                         \
    }                                                                                              \
    if ((square) < 0) {                                                                            \
        (square) = 0;                                                                              \
    }

// Moves the points one square to the right. The right depths go to the row before for the next row.
// Behind the last square of a row this reads and writes one entry too many (depths[64] is "cut"), without an effect.
#define NEXT_SQUARE()                                                                              \
    {                                                                                              \
        s32 xy0 = WORD(work->points[1]);                                                           \
        s32 y;                                                                                     \
        s32 xy1 = WORD(work->points[3]);                                                           \
                                                                                                   \
        WORD(work->points[0]) = xy0;                                                               \
        xy0 <<= 16;                                                                                \
        xy0 >>= 16;                                                                                \
        xy0 += SUB_CELL_SIZE;                                                                      \
        work->points[1].x = xy0;                                                                   \
        WORD(work->points[2]) = xy1;                                                               \
        xy1 <<= 16;                                                                                \
        xy1 >>= 16;                                                                                \
        y = depth[1];                                                                              \
        xy1 += SUB_CELL_SIZE;                                                                      \
        work->points[3].x = xy1;                                                                   \
        work->points[1].y = y;                                                                     \
        y = cell[1].floorY;                                                                        \
        cell++;                                                                                    \
        work->points[3].y = y;                                                                     \
        depth[1] = y;                                                                              \
        depth++;                                                                                   \
    }

// Gives two points the colours of their depths. A macro, because the offsets must be constants.
#define SET_COLORS(first, second)                                                                  \
    {                                                                                              \
        u32 color0;                                                                                \
        u32 color1;                                                                                \
                                                                                                   \
        gte_lhu(color0, work, points[first].y);                                                    \
        gte_lhu(color1, work, points[second].y);                                                   \
        color0 = work->colors[color0 / SUB_DEPTH_STEP];                                            \
        color1 = work->colors[color1 / SUB_DEPTH_STEP];                                            \
        work->points[first].color = color0;                                                        \
        work->points[second].color = color1;                                                       \
    }

#ifdef RETAIL_JP
// Copies a point by words. An assignment of the structure would keep the scheduler from mixing the copies.
#define COPY_POINT(to, from)                                                                       \
    word0 = WORD((from).x);                                                                        \
    word1 = WORD((from).z);                                                                        \
    word2 = (from).color;                                                                          \
    WORD((to).x) = word0;                                                                          \
    WORD((to).z) = word1;                                                                          \
    (to).color = word2

static inline void SetCorners(SeaWork* work, SeaPoint* p0, SeaPoint* p1, SeaPoint* p2) {
    s32 word0;
    s32 word1;
    s32 word2;

    COPY_POINT(work->corners[0], *p0);
    COPY_POINT(work->corners[1], *p1);
    COPY_POINT(work->corners[2], *p2);
}

static inline void SplitCorners(SeaWork* work, SeaPoint* corners) {
    work->level = 0;
    work->corner = corners;
    SubSeaSplit();
}

// The second triangle of a square. Its corners are copied before it is known whether it has to be split.
static inline void DrawSecondTriangle(SeaWork* work, SeaPoint* corners) {
    POLY_G3* poly;
    s32 value; // the flag, then the side of the triangle
    s32 far;
    s32 z1;
    s32 z2;
    s32 xy0;
    s32 xy1;
    s32 xy2;

    gte_ldpoints(work, 1, 3, 2);
    gte_rtpt();
    SetCorners(work, &work->points[1], &work->points[3], &work->points[2]);
    gte_readflag_b(value);
    gte_readsz_b(far, z1, z2);
    gte_readsxy_b(xy0, xy1, xy2);
    gte_nclip_b();
    work->flag = value;
    poly = work->poly;
    WORD(poly->r0) = work->code | work->points[1].color;
    WORD(poly->x0) = xy0;
    WORD(poly->x1) = xy1;
    WORD(poly->x2) = xy2;
    // Not MAX_DEPTH: with its loop the code differs.
    if (far < z1) {
        far = z1;
    }
    if (far < z2) {
        far = z2;
    }
    far >>= 2;
    work->otz = far;
    gte_mfc2(value, 24);
    if (far >= SUB_OT_LENGTH || value <= 0) {
        return;
    }
    if (work->flag >= 0) {
        POLY_G3* poly = work->poly;
        u32 color1 = work->points[3].color;
        u32 color2 = work->points[2].color;
        OT_TYPE* entry;

        WORD(poly->r1) = color1;
        WORD(poly->r2) = color2;
        entry = &work->ot[work->otz];
        ADD_POLY(entry, poly);
    } else {
        SplitCorners(work, corners);
    }
}
#endif

// Draws the line of a square and fills it. The points are in the GTE; corners is only for JP.
static inline void DrawSquare(SeaWork* work, SeaPoint* corners) {
    LINE_F3* line;
    s32 flag;
    s32 far;
    s32 z1;
    s32 z2;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 side;

    gte_rtpt_b();
    SET_COLORS(0, 1);
    SET_COLORS(2, 3);
    gte_readflag_b(flag);
    gte_readsz_b(far, z1, z2);
    gte_readsxy_b(xy0, xy1, xy2);
    gte_nclip_b();
    line = work->line;
    work->flag = flag;
    WORD(line->r0) = work->lineColor;
    WORD(line->x0) = xy2;
    WORD(line->x1) = xy0;
    WORD(line->x2) = xy1;
    work->xy[0] = xy0;
    gte_readopz(side);
    if (side > 0) {
        MAX_DEPTH(far, z1, z2);
        far >>= 2;
        work->otz = far;
        line->pad = SUB_LINE_END;
        if (far >= SUB_OT_LENGTH) {
            return;
        }
        work->xy[1] = xy1;
        work->xy[2] = xy2;
        if (work->flag >= 0) {
            OT_TYPE* entry = &work->ot[work->otz];
            // The line, then the triangle. With a variable for each of them, and for each word, the registers differ.
            u32* prim = (u32*)work->line;
            u32 word0;
            u32 word1;
            u32 word2;

            SUB_LINK(entry, prim, LINE_F3);
            prim += sizeof(LINE_F3) / 4;
            work->line = (LINE_F3*)prim;
            prim = (u32*)work->poly;
            word0 = work->code;
            word1 = work->points[0].color;
            word0 |= word1;
            word1 = work->xy[0];
            word2 = work->points[1].color;
            PACKET_WORD(prim, 1) = word0;
            PACKET_WORD(prim, 3) = word2;
            PACKET_WORD(prim, 2) = word1;
            word0 = work->xy[1];
            word1 = work->points[2].color;
            word2 = work->xy[2];
            PACKET_WORD(prim, 4) = word0;
            PACKET_WORD(prim, 5) = word1;
            PACKET_WORD(prim, 6) = word2;
            SUB_LINK(entry, prim, POLY_G3);
            prim += sizeof(POLY_G3) / 4;
            work->poly = (POLY_G3*)prim;
        } else {
#ifdef RETAIL_JP
            SetCorners(work, &work->points[0], &work->points[1], &work->points[2]);
            SplitCorners(work, corners);
#else
            SubSeaTriangle(&work->points[0], &work->points[1], &work->points[2]);
#endif
        }
    }
#ifdef RETAIL_JP
    DrawSecondTriangle(work, corners);
#else
    SubSeaTriangle(&work->points[1], &work->points[3], &work->points[2]);
#endif
}

// Draws the line of a square that is not filled. The GTE has projected its points.
static inline void DrawLine(SeaWork* work) {
    LINE_F3* line;
    OT_TYPE* entry;
    s32 value; // the flag, a depth, then the side of the triangle
    s32 far;
    s32 z2;
    s32 xy0;
    s32 xy1;
    s32 xy2;
    u32 color;

    gte_readflag_b(value);
    line = work->line;
    if (value < 0) {
        return;
    }
    gte_readsxy_b(xy0, xy1, xy2);
    gte_readsz_b(far, value, z2);
    gte_nclip_b();
    color = work->lineColor;
    WORD(line->x0) = xy2;
    WORD(line->x1) = xy0;
    WORD(line->x2) = xy1;
    WORD(line->r0) = color;
    // Not MAX_DEPTH: its loop would give "far" the register of "value".
    if (far < value) {
        far = value;
    }
    if (far < z2) {
        far = z2;
    }
    far >>= 2;
    if (far >= SUB_OT_LENGTH) {
        return;
    }
    gte_mfc2(value, 24);
    line->pad = SUB_LINE_END;
    if (value > 0) {
        entry = &work->ot[far];
        SUB_LINK(entry, line, LINE_F3);
        line++;
        work->line = line;
    }
}

// Draws the sea floor as a net of lines, and fills the squares near viewPos of the player by their depth.
void SubDrawSeaFloor(void) {
    SeaWork* work = SEA_WORK;
    SubMapCell* cell;
    u16* depth;
    SeaPoint* corners;
    u32 row;
    u32 column;
    s32 i;
    s32 j;
    s32 first;
    s32 last;
    s16 x;
    s16 z;

    work->poly = g_SubSeaPolys[g_SubBuffer];
    work->line = g_SubSeaLines[g_SubBuffer];
    work->ot = g_SubOt[g_SubBuffer];
    work->lineColor = g_SubSeaLineColor | SUB_CODE_LINE_F3;
    work->code = g_SubSeaBlend ? SUB_CODE_POLY_G3 | SEA_BLEND : SUB_CODE_POLY_G3;

    // The window of the squares that are filled. Column 64 does not exist, so x0 can also mean "none".
    z = (SEA_EDGE - g_SubPlayer.viewPos.vz) / SUB_CELL_SIZE;
    x = (g_SubPlayer.viewPos.vx + SEA_EDGE) / SUB_CELL_SIZE;
    work->z0 = z + g_SubWindowZ[0];
    CLAMP_SQUARE(work->z0, SUB_MAP_SIDE - 1);
    work->z1 = z + g_SubWindowZ[1];
    CLAMP_SQUARE(work->z1, SUB_MAP_SIDE - 1);
    work->x0 = x + g_SubWindowX[0];
    CLAMP_SQUARE(work->x0, SUB_MAP_SIDE);
    work->x1 = x + g_SubWindowX[1];
    CLAMP_SQUARE(work->x1, SUB_MAP_SIDE);

    for (i = 0; i < SUB_DEPTH_STEPS + 1; i++) {
        work->colors[i] = g_SubSeaColors[i];
    }
    for (j = 0; j < SUB_MAP_SIDE; j++) {
        work->depths[j] = g_SubMapCells[j].floorY;
    }
    // The original waits for g_SubFov with a nop, although what follows could fill it: only the end of a loop, which
    // the scheduler does not cross, gives that here. Without it 20 lines differ, and 19 at best with volatile, as a
    // part of the loops or at another place in the function.
    do {
        work->near = g_SubFov / 2;
#ifdef RETAIL_JP
        work->maxLevel = g_SubSeaMaxLevel;
#endif
    } while (0);

    row = 1;
    cell = &g_SubMapCells[SUB_MAP_SIDE];
    corners = work->corners;
    work->points[1].z = work->points[0].z = SEA_EDGE;
    work->points[3].z = work->points[2].z = SEA_EDGE - SUB_CELL_SIZE;
    do {
        u16 y0 = work->depths[0];
        u16 y1 = work->depths[1];

        depth = &work->depths[1];
        column = 1;
        work->points[2].x = work->points[0].x = -SEA_EDGE;
        work->points[3].x = work->points[1].x = -SEA_EDGE + SUB_CELL_SIZE;
        work->points[0].y = y0;
        work->points[1].y = y1;
        y0 = cell[0].floorY;
        y1 = cell[1].floorY;
        cell++;
        work->points[2].y = y0;
        work->depths[0] = y0;
        work->points[3].y = y1;
        work->depths[1] = y1;
        do {
            gte_ldpoints(work, 0, 1, 2);
            gte_lh(first, work, z0);
            gte_lh(last, work, z1);
            if (row >= (u32)first && row <= (u32)last) {
                first = work->x0;
                gte_lh(last, work, x1);
                if (column >= (u32)first && column <= (u32)last) {
                    DrawSquare(work, corners);
                    NEXT_SQUARE();
                    continue;
                }
            }
            // The points of the next square are set while the GTE works.
            gte_rtpt_b();
            NEXT_SQUARE();
            DrawLine(work);
        } while (++column < SUB_MAP_SIDE);
        row++;
        work->points[1].z = work->points[0].z -= SUB_CELL_SIZE;
        work->points[3].z = work->points[2].z -= SUB_CELL_SIZE;
    } while (row < SUB_MAP_SIDE);

    // Nothing reads these two.
    g_SubSeaPolyCount = work->poly - g_SubSeaPolys[g_SubBuffer];
    g_SubSeaLineBytes = (u8*)work->line - (u8*)g_SubSeaLines[g_SubBuffer];
}

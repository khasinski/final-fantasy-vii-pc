//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true
// SubDrawColumns still needs signed scratchpad loads from loads.h. See docs/submar-exceptions.md.
// What decided the rest, perhaps of use elsewhere:
// - FORCE_ADDR, and loads of the GTE at an offset of the scratchpad ("i") in place of an address ("m").
// - gte_ldv1_2: two statements that both compute the address, so that cc1 moves it out of the loops.
// - gte_ldbkdir_3 with three variables that are 0: one becomes a constant, needs a register again and takes s3, which
//   is why the target saves s3 and never uses it.
// - Results of the GTE go into variables of the root, and some variables have a second use (see their comments).

#include "submar.h"
#include "gte.h"
#include "loads.h"

// Places on the screen and depths into the scratchpad, two at a time.
#define gte_stsxy01_at(base, offset)                                                               \
    gte_swc2(12, base, offset);                                                                    \
    gte_swc2(13, base, (offset) + 4)
#define gte_stsz12_at(base, offset)                                                                \
    gte_swc2(17, base, offset);                                                                    \
    gte_swc2(18, base, (offset) + 4)
// The colour of the first light: red, green in the upper half, and blue.
#define gte_ldlight1(r, g, b)                                                                      \
    gte_ctc2(r, 16);                                                                               \
    gte_ctc2(g, 17);                                                                               \
    gte_ctc2(b, 19)

// The direction of the light into vector 1, in two steps.
#define gte_ldv1_2(v)                                                                              \
    gte_lwc2(2, v, 0);                                                                             \
    gte_lwc2(3, v, 4)
// A vector at an offset of the scratchpad.
#define gte_ldv_at(reg0, reg1, base, offset)                                                       \
    gte_lwc2(reg0, base, offset);                                                                  \
    gte_lwc2(reg1, base, (offset) + 4)
#define gte_ctc2_r(value, reg) gte_ctc2(value, reg)
#define gte_ldbkdir_3(r, g, b)                                                                     \
    gte_ctc2_r(r, 13);                                                                             \
    gte_ctc2_r(g, 14);                                                                             \
    gte_ctc2_r(b, 15)

// The scratchpad while the columns are drawn. This function does not use the fields named pad.
typedef struct {
    /* 0x000 */ SVECTOR v[4];
    /* 0x020 */ u8 pad20[0x20];
    /* 0x040 */ s32 top[2]; // the upper edge of a piece of a wall on the screen; its depths are in topZ
    /* 0x048 */ s32 bottom[2];
    /* 0x050 */ u8 pad50[0x10];
    /* 0x060 */ s32 topZ[2];
    /* 0x068 */ u8 pad68[0x18];
    /* 0x080 */ s32 clip;
    /* 0x084 */ s32 pad84;
    /* 0x088 */ s32 otz;
    /* 0x08C */ u32 code;
    /* 0x090 */ s32 normal[2]; // an SVECTOR that points into the column, as the light does
    /* 0x098 */ u8 pad98[0x14];
    /* 0x0AC */ s16 x;
    /* 0x0AE */ s16 z;
    /* 0x0B0 */ SVECTOR lightPos;
    /* 0x0B8 */ SVECTOR lightDir;
    /* 0x0C0 */ CVECTOR lightColor;
    /* 0x0C4 */ s32 lightFar;
    /* 0x0C8 */ s32 lightMinCos;
    /* 0x0CC */ u16 topY;
    /* 0x0CE */ u16 downY;
    /* 0x0D0 */ u16 leftY;
    /* 0x0D2 */ u16 rightY;
    /* 0x0D4 */ u16 upY;
    /* 0x0D6 */ u16 wallEnd;
    /* 0x0D8 */ s32 padD8;
    /* 0x0DC */ OT_TYPE* ot;
    /* 0x0E0 */ s32 padE0;
    /* 0x0E4 */ s16 xMax;
    /* 0x0E6 */ s16 xMin;
    /* 0x0E8 */ s16 zMax;
    /* 0x0EA */ s16 zMin;
    /* 0x0EC */ u8 padEC[8];
    /* 0x0F4 */ s32 dist;
    /* 0x0F8 */ s32 padF8;
    /* 0x0FC */ u32 side;
    /* 0x100 */ s32 found;
    /* 0x104 */ u32 colors[SUB_DEPTH_STEPS + 1];
} ColumnWork;

// Draws the columns that rise from the sea floor around viewPos of the player: their tops, and the walls down to lower
// neighbours. The searchlight of the player gives every polygon its colour. Returns the end of the polygons.
POLY_F4* SubDrawColumns(void) {
    ColumnWork* w;
    s32 x;
    s32 z;
    POLY_F4* poly;
    SubMapCell* cell;
    s16 cx;
    s16 cz;
    s16 z0;
    s16 z1;
    s16 rowOffset;
    s32 pastLastRow;

    w = (ColumnWork*)PSX_SCRATCHPAD(0x000);
    w->code = SUB_CODE_POLY_F4;
    w->ot = g_SubOt[g_SubBuffer];
    poly = g_SubColumnPrims[g_SubBuffer];
    WORD(w->lightPos.vx) = WORD(g_SubLight.pos.vx);
    WORD(w->lightPos.vz) = WORD(g_SubLight.pos.vz);
    WORD(w->lightDir.vx) = WORD(g_SubLight.dir.vx);
    WORD(w->lightDir.vz) = WORD(g_SubLight.dir.vz);
    WORD(w->lightColor) = WORD(g_SubLightColor);
    w->lightFar = g_SubLightFar;
    w->lightMinCos = g_SubLightMinCos;
    for (x = 0; x < SUB_DEPTH_STEPS + 1; x++) {
        w->colors[x] = g_SubColumnColors[x];
    }
    w->normal[0] = SUB_ONE << 16;
    w->normal[1] = 0;

    cz = (SUB_SEA_HALF - g_SubPlayer.viewPos.vz) / SUB_CELL_SIZE;
    cx = (g_SubPlayer.viewPos.vx + SUB_SEA_HALF) / SUB_CELL_SIZE;
    if ((w->zMax = cz + g_SubWindowZ[1]) >= SUB_MAP_SIDE) {
        w->zMax = SUB_MAP_SIDE - 1;
    }
    if (w->zMax < 0) {
        w->zMax = 0;
    }
    if ((w->zMin = cz + g_SubWindowZ[0]) >= SUB_MAP_SIDE) {
        w->zMin = SUB_MAP_SIDE - 1;
    }
    if (w->zMin < 0) {
        w->zMin = 0;
    }
    if ((w->xMax = cx + g_SubWindowX[1]) >= SUB_MAP_SIDE) {
        w->xMax = SUB_MAP_SIDE - 1;
    }
    if (w->xMax < 0) {
        w->xMax = 0;
    }
    if ((w->xMin = cx + g_SubWindowX[0]) >= SUB_MAP_SIDE) {
        w->xMin = SUB_MAP_SIDE - 1;
    }
    if (w->xMin < 0) {
        w->xMin = 0;
    }

    {
        s32 r;
        s32 g;
        s32 b;

        r = g = b = 0;
        gte_ldbkdir_3(r, g, b);
    }
    for (z = w->zMax; z >= w->zMin; z--) {
        z0 = SUB_SEA_HALF - z * SUB_CELL_SIZE;
        z1 = z0 - SUB_CELL_SIZE;
        w->v[0].vz = z0;
        w->v[1].vz = z0;
        w->v[2].vz = z1;
        w->v[3].vz = z1;
        for (x = w->xMax; x >= w->xMin; x--) {
            cell = &g_SubMapCells[z * SUB_MAP_SIDE + x];
            w->topY = cell->topY;
            if (w->topY != cell->floorY) {
                s32 dx;
                s32 dy;
                s32 dz;
                s32 square; // of the distance, then its root, then the shift
                s32 scale;
                s32 zeros; // first the square of Z, last the strength of the light
                s32 shift; // first the square of Y
                s32 flag;  // then the side of the top that is seen
                s32 otz;
                s32 cos;
                s32 minCos;
                s32 r;
                s32 g;
                s32 b;
                s32 depth;
                u32 color;
                s16 x0;
                s16 x1;
                s32 dist;
                s32 far;

                depth = cell->mineY;
                color = w->code | w->colors[depth / SUB_DEPTH_STEP];
                gte_mtc2(color, 6);
                x0 = x * SUB_CELL_SIZE - SUB_SEA_HALF;
                x1 = x * SUB_CELL_SIZE - (SUB_SEA_HALF - SUB_CELL_SIZE);
                w->v[0].vx = x0;
                w->v[2].vx = x0;
                w->v[1].vx = x1;
                w->v[3].vx = x1;
                w->v[3].vy = w->v[2].vy = w->v[1].vy = w->v[0].vy = w->topY;

                gte_lh(dx, w, v[0].vx);
                gte_lh(dy, w, v[0].vy);
                gte_lh(dz, w, v[0].vz);
                dx -= w->lightPos.vx;
                dx += SUB_CELL_SIZE / 2;
                dy -= w->lightPos.vy;
                dz -= w->lightPos.vz;
                dz -= SUB_CELL_SIZE / 2;
                gte_ldir(dx, dy, dz);
                gte_sqr0();
                gte_nop();
                gte_readmac(square, shift, zeros);
                square += shift;
                square += zeros;
                gte_ldlzc(square);
                gte_ldir(dx, dy, dz);
                gte_readzeros(zeros);
                zeros = (zeros >> 1) << 1;
                shift = (31 - zeros) / 2;
                SUB_ROOT_PLACE(square, zeros)
                scale = g_SubInvSqrt[square - 64];
                gte_mtc2(scale, 8);
                square = (g_SubSqrt[square - 64] << shift) >> 12;
                dist = square;
                w->dist = square;
                square = shift;
                if (w->lightFar < dist) {
                    continue;
                }
                gte_gpf0_b();
                gte_ldv3c(&w->v[0]);
                gte_readmac(dx, dy, dz);
                gte_rtpt_b();
                dx = (dx >> square) & 0xFFFF;
                dx |= (dy >> square) << 16;
                dz = (dz >> square) & 0xFFFF;
                gte_ctc2(dx, 8);
                gte_ctc2(dz, 9);
                gte_readflag_b(flag);
                gte_stsxy3_f3(poly);
                gte_nclip_b();
                if (flag < 0) {
                    continue;
                }
                gte_ldv_at(0, 1, w, OFFSET_OF(ColumnWork, v[3]));
                gte_ldv1_2(&w->lightDir);
                gte_readopz(flag);
                gte_rtps_b();
                if (flag <= 0) {
                    continue;
                }
                gte_ldlight1(0, 0, 0);
                gte_readflag_b(flag);
                gte_swc2(14, poly, OFFSET_OF(POLY_F4, x3));
                if (flag < 0) {
                    continue;
                }
                gte_avsz4_b();
                gte_ldv_at(0, 1, w, OFFSET_OF(ColumnWork, normal));
                gte_mfc2(otz, 7);
                gte_swc2(7, w, OFFSET_OF(ColumnWork, otz));
                if (otz >= SUB_OT_LENGTH) {
                    continue;
                }
                gte_llv1_b();
                zeros = 0;
                r = w->lightColor.r;
                g = w->lightColor.g;
                b = w->lightColor.b;
                gte_mfc2(cos, 25);
                minCos = w->lightMinCos;
                if (cos >= minCos) {
                    zeros = (cos - minCos) * 128 / (SUB_ONE - minCos);
                    if (zeros > 128) {
                        zeros = 128;
                    }
                    far = w->lightFar;
                    zeros = g_SubLightFalloff[zeros] * (far - w->dist) / far;
                }
                if (zeros > 0) {
                    gte_ldir(r, g, b);
                    gte_mtc2(zeros, 8);
                    gte_gpf0();
                    gte_nop();
                    gte_readmac(r, g, b);
                    r >>= 8;
                    g >>= 8;
                    g <<= 16;
                    b >>= 8;
                    gte_ldlight1(r, g, b);
                }
                gte_nccs();
                {
                    OT_TYPE* entry;

                    entry = &w->ot[w->otz];
                    SUB_LINK(entry, poly, POLY_F4);
                    poly++;
                }
                // The colour of the polygon before this one.
                gte_swc2(22, poly, OFFSET_OF(POLY_F4, r0) - (s32)sizeof(POLY_F4));
            }
        }
    }

    // Set up the first wall row before the loop. Its offset fills the branch delay slot.
    z = w->zMax;
    pastLastRow = z < w->zMin;
    rowOffset = z * SUB_CELL_SIZE;
    if (pastLastRow) {
        return poly;
    }
    for (;;) {
        w->z = SUB_SEA_HALF - rowOffset;
        for (x = w->xMax; x >= w->xMin; x--) {
            s32 zero = 0;
            u16 edge;

            cell = &g_SubMapCells[z * SUB_MAP_SIDE + x];
            WORD(w->topY) = WORD(cell->topY);
            WORD(w->leftY) = WORD(cell->leftY);
            WORD(w->upY) = WORD(cell->upY);
            w->topY = cell->topY;
            if (w->topY == cell->floorY) {
                continue;
            }
            {
                u32 depth = cell->mineY; // then the colour; with a variable for each the code differs

                depth = w->code | w->colors[depth / SUB_DEPTH_STEP];
                gte_mtc2(depth, 6);
            }
            gte_ldbkdir(zero, zero, zero);
            w->x = x * SUB_CELL_SIZE - SUB_SEA_HALF;
            w->side = 0;
            do {
                u32 y;
                u32 step;
                s16 y0;

                w->found = 0;
                switch (w->side++) {
                case 0: {
                    s16 x0;
                    s16 x1;
                    s16 z1;

                    edge = w->downY;
                    if (w->topY < edge) {
                        w->wallEnd = edge;
                        w->normal[0] = 0;
                        w->normal[1] = SUB_ONE;
                        w->found = 1;
                        x0 = w->x;
                        x1 = x0 + SUB_CELL_SIZE;
                        z1 = w->z - SUB_CELL_SIZE;
                        w->v[0].vx = x0;
                        w->v[2].vx = x0;
                        w->v[1].vx = x1;
                        w->v[3].vx = x1;
                        w->v[0].vz = z1;
                        w->v[1].vz = z1;
                        w->v[2].vz = z1;
                        w->v[3].vz = z1;
                    }
                    break;
                }
                case 1: {
                    s16 x0;
                    s16 x1;
                    s16 z0;

                    edge = w->upY;
                    if (w->topY < edge) {
                        w->wallEnd = edge;
                        w->normal[0] = 0;
                        w->normal[1] = -SUB_ONE & 0xFFFF;
                        w->found = 1;
                        x0 = w->x;
                        z0 = w->z;
                        x1 = x0 + SUB_CELL_SIZE;
                        w->v[1].vx = x0;
                        w->v[3].vx = x0;
                        w->v[0].vx = x1;
                        w->v[2].vx = x1;
                        w->v[0].vz = z0;
                        w->v[1].vz = z0;
                        w->v[2].vz = z0;
                        w->v[3].vz = z0;
                    }
                    break;
                }
                case 2: {
                    s16 x0;
                    s16 z0;
                    s16 z1;

                    edge = w->leftY;
                    if (w->topY < edge) {
                        w->wallEnd = edge;
                        w->normal[0] = SUB_ONE;
                        w->normal[1] = 0;
                        w->found = 1;
                        z0 = w->z;
                        x0 = w->x;
                        z1 = z0 - SUB_CELL_SIZE;
                        w->v[0].vx = x0;
                        w->v[1].vx = x0;
                        w->v[2].vx = x0;
                        w->v[3].vx = x0;
                        w->v[0].vz = z0;
                        w->v[2].vz = z0;
                        w->v[1].vz = z1;
                        w->v[3].vz = z1;
                    }
                    break;
                }
                case 3: {
                    s16 x1;
                    s16 z0;
                    s16 z1;

                    edge = w->rightY;
                    if (w->topY < edge) {
                        w->wallEnd = edge;
                        w->normal[0] = -SUB_ONE & 0xFFFF;
                        w->normal[1] = 0;
                        w->found = 1;
                        x1 = w->x + SUB_CELL_SIZE;
                        z0 = w->z;
                        z1 = z0 - SUB_CELL_SIZE;
                        w->v[0].vx = x1;
                        w->v[1].vx = x1;
                        w->v[2].vx = x1;
                        w->v[3].vx = x1;
                        w->v[1].vz = z0;
                        w->v[3].vz = z0;
                        w->v[0].vz = z1;
                        w->v[2].vz = z1;
                    }
                    break;
                }
                }
                if (!w->found) {
                    continue;
                }

                // The wall is drawn in pieces that end where the height is a multiple of 64, or at its end.
                y = w->topY;
                y0 = y;
                w->v[0].vy = y0;
                w->v[1].vy = y0;
                gte_ldv_at(0, 1, w, OFFSET_OF(ColumnWork, v[0]));
                gte_ldv_at(2, 3, w, OFFSET_OF(ColumnWork, v[1]));
                gte_rtpt();
                step = SUB_DEPTH_STEP - y % SUB_DEPTH_STEP;
                if (y + step > w->wallEnd) {
                    step = w->wallEnd - y;
                }
                w->v[2].vy = y0;
                w->v[0].vy = y + step;
                w->v[1].vy = y + step;
                gte_stsxy01_at(w, OFFSET_OF(ColumnWork, top));
                gte_stsz12_at(w, OFFSET_OF(ColumnWork, topZ));
                do {
                    s32 dx; // then the blue of the light
                    s32 dy;
                    s32 dz;
                    s32 square; // of the distance; first a place of the other end, last the entry of the ordering table
                    s32 scale;
                    s32 zeros; // first the square of Z
                    s32 shift; // first the square of Y
                    s32 t0;    // t0 and t1: the depths of the upper edge, then its places on the screen
                    s32 t1;
                    s32 flag;
                    s32 light;
                    s32 cos; // first the side of the wall that is seen
                    s32 minCos;
                    s32 r;
                    s32 g;

                    // The middle of the piece
                    dx = w->v[0].vx;
                    gte_lh(square, w, v[1].vx);
                    gte_lh(dy, w, v[0].vy);
                    dx += square;
                    gte_lh(square, w, v[2].vy);
                    dx /= 2;
                    gte_lh(dz, w, v[0].vz);
                    dy += square;
                    gte_lh(square, w, v[1].vz);
                    dy /= 2;
                    dz += square;
                    dz /= 2;
                    dx -= w->lightPos.vx;
                    dy -= w->lightPos.vy;
                    dz -= w->lightPos.vz;
                    gte_ldir(dx, dy, dz);
                    gte_ldv_at(0, 1, w, OFFSET_OF(ColumnWork, v[0]));
                    gte_sqr0_b();
                    gte_ldv_at(2, 3, w, OFFSET_OF(ColumnWork, v[1]));
                    gte_ldv_at(4, 5, w, OFFSET_OF(ColumnWork, v[1]));
                    gte_nop();
                    gte_readmac(square, shift, zeros);
                    square += shift;
                    square += zeros;
                    gte_ldlzc(square);
                    gte_ldir(dx, dy, dz);
                    gte_readzeros(zeros);
                    zeros = (zeros >> 1) << 1;
                    shift = (31 - zeros) / 2;
                    SUB_ROOT_PLACE(square, zeros)
                    scale = g_SubInvSqrt[square - 64];
                    gte_mtc2(scale, 8);
                    gte_gpf0();
                    square = (g_SubSqrt[square - 64] << shift) >> 12;
                    if (w->lightFar < (w->dist = square)) {
                        y += step;
                        step = w->wallEnd - y;
                        if (step > SUB_DEPTH_STEP) {
                            step = SUB_DEPTH_STEP;
                        }
                        continue;
                    }
                    gte_readmac(dx, dy, dz);
                    gte_rtpt_b();
                    dx = (dx >> shift) & 0xFFFF;
                    dx |= (dy >> shift) << 16;
                    dz = (dz >> shift) & 0xFFFF;
                    gte_ctc2(dx, 8);
                    gte_ctc2(dz, 9);
                    y += step;
                    t0 = w->topZ[0];
                    t1 = w->topZ[1];
                    step = w->wallEnd - y;
                    if (step > SUB_DEPTH_STEP) {
                        step = SUB_DEPTH_STEP;
                    }
                    w->v[2].vy = y;
                    w->v[0].vy = y + step;
                    w->v[1].vy = y + step;
                    gte_readflag_b(flag);
                    gte_stsxy01_at(w, OFFSET_OF(ColumnWork, bottom));
                    gte_mtc2(t0, 16);
                    gte_mtc2(t1, 19);
                    gte_stsz12_at(w, OFFSET_OF(ColumnWork, topZ));
                    gte_avsz4_b();
                    t0 = w->top[0];
                    t1 = w->top[1];
                    w->top[0] = w->bottom[0];
                    w->top[1] = w->bottom[1];
                    if (flag < 0) {
                        continue;
                    }
                    gte_nop();
                    gte_mtc2(t0, 14);
                    gte_readotz(square);
                    if (square >= SUB_OT_LENGTH) {
                        continue;
                    }
                    w->otz = square;
                    gte_nclip_b();
                    WORD(poly->x0) = t0;
                    WORD(poly->x1) = t1;
                    WORD(poly->x2) = w->bottom[0];
                    WORD(poly->x3) = w->bottom[1];
                    gte_swc2(24, w, OFFSET_OF(ColumnWork, clip));
                    gte_mtc2(t1, 15);
                    gte_nclip();
                    gte_nop();
                    gte_ldv1_2(&w->lightDir);
                    gte_readopz(cos);
                    if (w->clip >= 0 && cos <= 0) {
                        continue;
                    }
                    light = 0;
                    gte_llv1();
                    r = w->lightColor.r;
                    g = w->lightColor.g;
                    dx = w->lightColor.b;
                    gte_ldv_at(0, 1, w, OFFSET_OF(ColumnWork, normal));
                    gte_ldlight1(0, 0, 0);
                    gte_mfc2(cos, 25);
                    minCos = w->lightMinCos;
                    if (cos >= minCos) {
                        light = (cos - minCos) * 128 / (SUB_ONE - minCos);
                        if (light > 128) {
                            light = 128;
                        }
                        light = g_SubLightFalloff[light] * (g_SubLightFar - w->dist) / w->lightFar;
                    }
                    if (light > 0) {
                        gte_ldir(r, g, dx);
                        gte_mtc2(light, 8);
                        gte_gpf0();
                        gte_readmac(r, g, dx);
                        r >>= 8;
                        g >>= 8;
                        g <<= 16;
                        dx >>= 8;
                        gte_ldlight1(r, g, dx);
                    }
                    gte_nccs();
                    {
                        OT_TYPE* entry;

                        entry = &w->ot[w->otz];
                        SUB_LINK(entry, poly, POLY_F4);
                        poly++;
                    }
                    // The colour of the polygon before this one.
                    gte_swc2(22, poly, OFFSET_OF(POLY_F4, r0) - (s32)sizeof(POLY_F4));
                } while (y < w->wallEnd);
            } while (w->side < 4);
        }
        z--;
        pastLastRow = z < w->zMin;
        if (pastLastRow) {
            break;
        }
        rowOffset = z * SUB_CELL_SIZE;
    }
    return poly;
}

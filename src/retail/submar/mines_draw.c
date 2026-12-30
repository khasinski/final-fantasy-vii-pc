//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

#define MINE_CORNERS 6
#define MINE_FACES 8

typedef struct {
    /* 0x00 */ u8 pad00[0x20];
    /* 0x20 */ OT_TYPE* ot;
    /* 0x24 */ SVECTOR* mine;
    /* 0x28 */ SVECTOR* corners;
    /* 0x2C */ u32* faces;
    /* 0x30 */ s32 left;
    /* 0x34 */ u32 face;
    /* 0x38 */ u32 code;
    /* 0x3C */ s32 pad3C;
    /* 0x40 */ s32 x; // the player
    /* 0x44 */ s32 y;
    /* 0x48 */ s32 z;
    /* 0x4C */ s32 waveDist; // how far the wave of the sonar is
    /* 0x50 */ s32 waveWidth;
    /* 0x54 */ s32 dist;
    /* 0x58 */ s32 range;
    /* 0x5C */ s32 light;
    /* 0x60 */ SVECTOR cornerTable[MINE_CORNERS];
    /* 0x90 */ u32 faceTable[MINE_FACES];
} MineWork;

#define MINE_WORK ((MineWork*)PSX_SCRATCHPAD(0x000))

// A mine is an octahedron. The three low bytes of a face are the numbers of its corners.
extern SVECTOR g_SubMineCorners[MINE_CORNERS];
extern u32 g_SubMineFaces[MINE_FACES];
extern u32 g_SubMineColors[MINE_FACES];
POLY_F3 g_SubMinePrims[2][SUB_MINES * MINE_FACES];

// SubDrawMines matches with a temporary exception: gte_ldlight of gte.h also names $12 as changed. The original leaves
// $12 free in the loop over the mines, and the compiler does not. nonmatching/retail/submar/mines_draw.c has the form
// without it, and docs/submar-exceptions.md what was tried.

// Draws the mines that the wave of the sonar reaches now, and those that explode.
void SubDrawMines(void) {
    MineWork* work = MINE_WORK;
    POLY_F3* prim;
    s32 dist;

    work->mine = g_SubMinePlaces;
    work->corners = work->cornerTable;
    work->faces = work->faceTable;
    work->waveDist = 1;
    prim = g_SubMinePrims[g_SubBuffer];
    work->ot = g_SubOt[g_SubBuffer];
    work->left = g_SubMineCount;
    work->x = g_SubPlayer.pos.vx >> 12;
    work->y = g_SubPlayer.pos.vy >> 12;
    work->z = g_SubPlayer.pos.vz >> 12;
    work->waveWidth = g_SubSonarWidth;
    work->range = g_SubSonarRange;
    if (g_SubSonarOn) {
        dist = g_SubSonarDist + g_SubSonarSpeed;
        if (g_SubSonarRange + g_SubSonarWidth < dist) {
            dist = 1;
            g_SubSonarOn = 0;
        }
        g_SubSonarDist = dist;
        work->waveDist = dist;
    }
    work->code = SUB_CODE_POLY_F3;
    {
        u32* from = (u32*)g_SubMineCorners;
        u32* to = (u32*)work->corners;
        u32 i;

        for (i = 0; i < sizeof(g_SubMineCorners) / 4; i++) {
            *to++ = *from++;
        }
    }
    {
        u32* from = g_SubMineFaces;
        u32* to = work->faces;
        u32 i;

        for (i = 0; i < MINE_FACES; i++) {
            *to++ = *from++;
        }
    }

    do {
        SubMapCell* cell;
        s32 mineX, mineY, mineZ;
        s32 dx, dy, dz;
        s32 flags;

        mineX = work->mine->vx;
        mineY = work->mine->vy;
        mineZ = work->mine->vz;
        dx = mineX - work->x;
        dy = mineY - work->y;
        dz = mineZ - work->z;
        gte_ldir(dx, dy, dz);
        gte_sqr0();
        cell = &g_SubMapCells[work->mine->pad];
        flags = cell->flags;
        if (!(flags & SUB_CELL_MINE)) {
            continue;
        }
        if (flags & SUB_CELL_EXPLODING) {
            work->dist = 0;
            work->light = (cell->flags & SUB_CELL_FRAMES) * 32;
        } else {
            s32 xx;
            s32 dist;
            s32 range;
            s32 zeros; // first the square of Y
            s32 shift; // first the square of Z
            s32 behind;

            gte_readmac(xx, zeros, shift);
            xx += zeros;
            xx += shift;
            gte_ldlzc(xx);
            gte_waitzeros(zeros);
            zeros = (zeros >> 1) << 1;
            shift = (31 - zeros) / 2;
            SUB_ROOT_PLACE(xx, zeros);
            xx = (g_SubSqrt[xx - 64] << shift) >> 12;
            work->dist = xx;
            if (xx >= work->range) {
                continue;
            }
            behind = work->waveDist - xx;
            if (behind < 0) {
                continue;
            }
            if (work->waveWidth < behind) {
                continue;
            }
            g_SubMapCells[work->mine->pad].flags |= SUB_CELL_SONAR;
            dist = work->dist;
            range = work->range;
            work->light =
                ((range - dist) << 12) / range * (work->waveWidth - (work->waveDist - dist)) / work->waveWidth;
        }

        for (work->face = 0; work->face < MINE_FACES; work->face++) {
            u32 face;
            s32 x, y, z;
            u32 color;
            s32 flag;
            s32 area;
            s32 depth;

            face = work->faces[work->face];
            x = work->corners[face & 0xFF].vx;
            y = work->corners[face & 0xFF].vy;
            z = work->corners[face & 0xFF].vz;
            x += mineX;
            y += mineY;
            z += mineZ;
            x = (x & 0xFFFF) | (y << 16);
            gte_mtc2(x, 0);
            gte_mtc2(z, 1);
            x = work->corners[(face >> 8) & 0xFF].vx + mineX;
            y = work->corners[(face >> 8) & 0xFF].vy + mineY;
            z = work->corners[(face >> 8) & 0xFF].vz + mineZ;
            x = (x & 0xFFFF) | (y << 16);
            gte_mtc2(x, 2);
            gte_mtc2(z, 3);
            x = work->corners[(face >> 16) & 0xFF].vx + mineX;
            y = work->corners[(face >> 16) & 0xFF].vy + mineY;
            z = work->corners[(face >> 16) & 0xFF].vz + mineZ;
            x = (x & 0xFFFF) | (y << 16);
            gte_mtc2(x, 4);
            gte_mtc2(z, 5);
            gte_rtpt();
            color = work->code | g_SubMineColors[work->face];
            gte_mtc2(color, 6);
            gte_mtc2(0, 8);
            gte_ldlight(work, OFFSET_OF(MineWork, light));
            gte_readflag_b(flag);
            gte_nclip_b();
            if (flag < 0) {
                break;
            }
            gte_stsxy3_f3(prim);
            gte_mfc2(area, 24);
            gte_avsz3_b();
            if (area > 0) {
                gte_mfc2(depth, 7);
                gte_dpcl_b();
                if (depth < SUB_OT_LENGTH) {
                    OT_TYPE* entry = &work->ot[depth];

                    SUB_LINK(entry, prim, POLY_F3);
                    prim++;
                    gte_strgb_m(prim[-1].r0);
                }
            }
        }
    } while (work->mine++, --work->left != 0);
}

//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

typedef struct {
    /* 0x000 */ SVECTOR points[12]; // both edges of the torpedo and of its trail
    /* 0x060 */ s32 xy[6];
    /* 0x078 */ OT_TYPE* ot;
    /* 0x07C */ s32 z0;
    /* 0x080 */ s32 z1;
    /* 0x084 */ s32 flag0;
    /* 0x088 */ s32 flag1;
    /* 0x08C */ u32 code;
    /* 0x090 */ s32 pad90; // not used
    /* 0x094 */ POLY_G4* prim;
    /* 0x098 */ u32* shades;
    /* 0x09C */ u32 heads[5][4];
    /* 0x0EC */ u32 tail[SUB_TRAIL_POINTS + 1];
    /* 0x104 */ SVECTOR width;
} TrailWork;

#define TRAIL_WORK ((TrailWork*)PSX_SCRATCHPAD(0x000))

// The rows of g_SubTrailHeads.
#define HEAD_RUNS 0
#define HEAD_STRAIGHT 1
#define HEAD_SPENT 2
#define HEAD_HIT 3
#define HEAD_GROUNDED 4

// The points at both sides of a place of the trail.
#define SET_EDGES(n, px, py, pz)                                                                   \
    work->points[n].vx = (px) + dx;                                                                \
    work->points[n].vy = (py) + dy;                                                                \
    work->points[n].vz = (pz) + dz;                                                                \
    work->points[n + 1].vx = (px) - dx;                                                            \
    work->points[n + 1].vy = (py) - dy;                                                            \
    work->points[n + 1].vz = (pz) - dz

// Takes three projected points, their flag and the farthest depth.
#define GET_POINTS(first, flag, z)                                                                 \
    {                                                                                              \
        s32 value;                                                                                 \
        s32 far;                                                                                   \
        s32 z1;                                                                                    \
        s32 z2;                                                                                    \
                                                                                                   \
        gte_readflag_b(value);                                                                     \
        gte_stsxy3_b(work->xy[first], work->xy[first + 1], work->xy[first + 2]);                   \
        work->flag = value;                                                                        \
        gte_readsz_b(far, z1, z2);                                                                 \
        if (far < z1) {                                                                            \
            far = z1;                                                                              \
        }                                                                                          \
        if (far < z2) {                                                                            \
            far = z2;                                                                              \
        }                                                                                          \
        far /= 4;                                                                                  \
        work->z = far;                                                                             \
    }

#define ADD_QUAD(z, a, b, c, d, n)                                                                 \
    if (work->z < SUB_OT_LENGTH) {                                                                 \
        POLY_G4* prim = work->prim;                                                                \
        u32* shades;                                                                               \
        u32 color;                                                                                 \
        s32 xy0;                                                                                   \
        s32 xy1;                                                                                   \
        OT_TYPE* entry;                                                                             \
                                                                                                   \
        xy0 = work->xy[a];                                                                         \
        xy1 = work->xy[b];                                                                         \
        shades = work->shades;                                                                     \
        color = shades[n] | work->code;                                                            \
        WORD(prim->x0) = xy0;                                                                      \
        WORD(prim->x1) = xy1;                                                                      \
        WORD(prim->r0) = color;                                                                    \
        WORD(prim->r1) = color;                                                                    \
        color = shades[n + 1];                                                                     \
        xy0 = work->xy[c];                                                                         \
        xy1 = work->xy[d];                                                                         \
        WORD(prim->r2) = color;                                                                    \
        WORD(prim->x2) = xy0;                                                                      \
        WORD(prim->r3) = color;                                                                    \
        WORD(prim->x3) = xy1;                                                                      \
        entry = &work->ot[work->z];                                                                \
        SUB_LINK(entry, prim, POLY_G4);                                                                   \
        prim++;                                                                                    \
        work->prim = prim;                                                                         \
    }

// Draws the torpedoes with their trails as bands of five quads.
void SubDrawTrails(void) {
    TrailWork* work = TRAIL_WORK;
    SubTorpedo* torpedo;
    u32* from;
    u32* to;
    u32 i;

    work->code = SUB_CODE_POLY_G4;
    work->prim = g_SubTrailPrims[g_SubBuffer];
    work->ot = g_SubOt[g_SubBuffer];
    from = g_SubTrailHeads[0];
    to = work->heads[0];
    i = 0;
    do {
        *to++ = *from++;
    } while (++i < sizeof(work->heads) / 4);
    {
        u32* from = g_SubTrailShades;
        u32* to = work->tail;

        i = 0;
        do {
            *to++ = *from++;
        } while (++i < SUB_TRAIL_POINTS + 1);
    }
    work->shades = work->tail;
    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_SetTransMatrix(&g_SubViewMatrix);

    for (i = 0; i < SUB_TORPEDOES; i++) {
        u32 flags = g_SubTorpedoes[i].flags;

        if (flags == SUB_TORPEDO_FREE) {
            continue;
        }
        if (flags == SUB_TORPEDO_RUNS) {
            work->shades[1] = work->shades[0] = work->heads[HEAD_RUNS][0];
        } else if (flags == SUB_TORPEDO_STRAIGHT) {
            work->shades[1] = work->shades[0] = work->heads[HEAD_STRAIGHT][0];
        } else if (flags == SUB_TORPEDO_HIT) {
            work->shades[1] = work->shades[0] = work->heads[HEAD_HIT][0];
        } else if (flags == SUB_TORPEDO_GROUNDED) {
            work->shades[1] = work->shades[0] = work->heads[HEAD_GROUNDED][0];
        } else {
            work->shades[1] = work->shades[0] = work->heads[HEAD_SPENT][0];
        }
        torpedo = &g_SubTorpedoes[i];
        {
            SVECTOR* point;
            s32 x, y, z;
            s32 dx, dy, dz;

            dx = torpedo->right.vx >> 10;
            dy = torpedo->right.vy >> 10;
            dz = torpedo->right.vz >> 10;
            work->width.vx = dx;
            work->width.vy = dy;
            work->width.vz = dz;
            point = torpedo->trail[0];
            x = torpedo->pos.vx;
            y = torpedo->pos.vy;
            z = torpedo->pos.vz;
            x >>= 12;
            y >>= 12;
            z >>= 12;
            SET_EDGES(0, x, y, z);
            x = point->vx;
            y = point->vy;
            z = point->vz;
            SET_EDGES(2, x, y, z);
            gte_ldv3c(&work->points[0]);
            point = torpedo->trail[1];
            gte_rtpt_b();
            x = point->vx;
            y = point->vy;
            z = point->vz;
            point = torpedo->trail[2];
            SET_EDGES(4, x, y, z);
            x = point->vx;
            y = point->vy;
            z = point->vz;
            SET_EDGES(6, x, y, z);
            GET_POINTS(0, flag0, z0);
        }
        {
            SVECTOR* point;
            s32 x, y, z;
            s32 dx, dy, dz;

            gte_ldv3c(&work->points[3]);
            point = torpedo->trail[3];
            gte_rtpt_b();
            dx = work->width.vx;
            dy = work->width.vy;
            dz = work->width.vz;
            x = point->vx;
            y = point->vy;
            z = point->vz;
            point = torpedo->trail[4];
            SET_EDGES(8, x, y, z);
            x = point->vx;
            y = point->vy;
            z = point->vz;
            SET_EDGES(10, x, y, z);
            GET_POINTS(3, flag1, z1);
        }

        gte_ldv3c(&work->points[6]);
        gte_rtpt();
        if (work->flag0 >= 0) {
            ADD_QUAD(z0, 0, 1, 2, 3, 0);
        }
        if (work->flag1 >= 0) {
            ADD_QUAD(z0, 2, 3, 4, 5, 1);
        }
        GET_POINTS(0, flag0, z0);
        gte_ldv3c(&work->points[9]);
        gte_rtpt();
        if (work->flag1 >= 0 && work->flag0 >= 0) {
            ADD_QUAD(z1, 4, 5, 0, 1, 2);
        }
        GET_POINTS(3, flag1, z1);
        if (work->flag0 >= 0) {
            ADD_QUAD(z0, 0, 1, 2, 3, 3);
        }
        if (work->flag1 >= 0) {
            ADD_QUAD(z1, 2, 3, 4, 5, 4);
        }
    }
}

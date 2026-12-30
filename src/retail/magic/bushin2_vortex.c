//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"
#include "effect_prims.h"

#define SIDES 32
#define SIDE_ANGLE (4096 / SIDES)
#define RADIUS 100
#define HEIGHT 400

// A cylinder of 32 sides, all as bright as asked for.
void MagicDrawVortex(s16 level) {
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    s32 p;
    s32 flag;
    u16 tpage;
    u16 clut;
    s32 otz;
    s16 i;
    u8 u;
    s32 color;
    POLY_FT4* prim;

    tpage = GetTPage(0, 1, 832, 0);
    clut = GetClut(128, 485);
    color = level | (level << 8) | (level << 16);
    prim = g_MagicPrimBuffer;
    for (i = 0; i < SIDES; i++) {
        a.vx = c.vx = (rsin(i * SIDE_ANGLE) * RADIUS) >> 12;
        a.vz = c.vz = (rcos(i * SIDE_ANGLE) * RADIUS) >> 12;
        b.vx = d.vx = (rsin((i + 1) * SIDE_ANGLE) * RADIUS) >> 12;
        b.vz = d.vz = (rcos((i + 1) * SIDE_ANGLE) * RADIUS) >> 12;
        a.vy = b.vy = -HEIGHT;
        c.vy = d.vy = 0;
        otz = RotTransPers4(&a, &b, &c, &d, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                            &flag);
        if (otz > 0) {
            setlen(prim, 9);
            PRIM_WORD(prim->r0) = color | FT4_CODE_TRANS;
            prim->u1 = i * 8 + 8;
            u = i * 8 + 8;
            prim->u0 = prim->u2 = i * 8;
            if (prim->u1 == 0) {
                u = 0xFF;
            }
            prim->v0 = prim->v1 = 0x80;
            prim->u1 = prim->u3 = u;
            prim->v2 = prim->v3 = 0xFF;
            prim->tpage = tpage;
            prim->clut = clut;
            addPrim(&g_CurrentDb->ot[otz >> 2], prim);
            prim++;
        }
    }
    g_MagicPrimBuffer = prim;
}

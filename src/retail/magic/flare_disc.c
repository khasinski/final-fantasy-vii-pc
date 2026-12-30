//! PSYQ=3.3 CC1=2.6.3
#include "flare_super.h"
#include "draw_model.h"
#include "effect_data.h"

#define FLARE_DISC_RADIUS 0x120

// The disc of the explosion on the ground. It darkens what lies behind it.
void MagicDrawFlareDisc(void) {
    MagicFlareEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR points[4];
    s32 p;
    s32 flag;
    POLY_FT4* poly;
    s32 level;
    s32 otz;

    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    points[0].vx = -FLARE_DISC_RADIUS;
    points[0].vy = -FLARE_DISC_RADIUS;
    points[0].vz = 0;
    points[1].vx = FLARE_DISC_RADIUS;
    points[1].vy = -FLARE_DISC_RADIUS;
    points[1].vz = 0;
    points[2].vx = -FLARE_DISC_RADIUS;
    points[2].vy = FLARE_DISC_RADIUS;
    points[2].vz = 0;
    points[3].vx = FLARE_DISC_RADIUS;
    points[3].vy = FLARE_DISC_RADIUS;
    points[3].vz = 0;
    poly = g_MagicPrimBuffer;
    level = 128;
    if (effect->frame >= FLARE_FADE_FRAME) {
        level -= (effect->frame - FLARE_FADE_FRAME) * (128 / FLARE_FADE_FRAMES);
    }
    level = level | (level << 8) | (level << 16);
    otz = RotAverage4(&points[0], &points[1], &points[2], &points[3], (s32*)&poly->x0, (s32*)&poly->x1,
                      (s32*)&poly->x2, (s32*)&poly->x3, &p, &flag);
    setPolyFT4(poly);
    PRIM_WORD(poly->r0) = level | FT4_CODE_TRANS;
    poly->tpage = PAGE(2, 960, 0);
    poly->clut = PALETTE(4);
    PRIM_HALF(poly->u0) = 0x8000;
    PRIM_HALF(poly->u1) = 0x8080;
    PRIM_HALF(poly->u2) = 0xFF00;
    PRIM_HALF(poly->u3) = 0xFF80;
    addPrim(&g_CurrentDb->ot[otz >> 2], poly);
    poly++;
    g_MagicPrimBuffer = poly;
    if (effect->frame >= FLARE_FADE_FRAME + FLARE_FADE_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        if (effect->size < 0) {
            effect->size = 0x7000;
        }
        effect->frame++;
    }
}

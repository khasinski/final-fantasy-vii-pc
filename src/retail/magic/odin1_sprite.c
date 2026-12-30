//! PSYQ=3.3 CC1=2.6.3
#include "model_prims.h"
#include "scaled_quad.h"
#include <inline_o.h>

typedef struct {
    u16 x, y;
    s32 otz;
    s32 p;
    s32 flag;
    s32 scale;
} MagicSpriteWork;

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    s32 otz;
    s32 p;
    s32 flag;
    s32 scale;
} MagicBandWork;

extern MagicSpriteWork* g_MagicSpriteWork; // in the scratchpad
extern MagicBandWork* g_MagicBandWork;     // in the scratchpad

#define PROJECT(point, xy, work)                                                                                       \
    gte_ldv0(point);                                                                                                   \
    gte_rtps();                                                                                                        \
    gte_stsxy(xy);                                                                                                     \
    gte_stdp(&(work)->p);                                                                                              \
    gte_stflg(&(work)->flag);                                                                                          \
    gte_stszotz(&(work)->otz)

// Pixels of the picture, 8 units of the space each, in pixels of the screen; scale is the parameter.
#define SCALED(value, work) ((((value) * (work)->scale) >> 9) * scale >> 12)

// A sprite that faces the camera, without setting a matrix for it: the point is in the space of the current one. Not
// used.
void* MagicAddSprite(SVECTOR* pos, s32 scale, SpriteRenderDesc* desc, OT_TYPE** ot, s32 otLen, void* buffer) {
    POLY_FT4* poly;
    ScaledQuad* quad;
    s32 count;
    s32 i;
    u8 u, v;
    VECTOR unused; // the original reserves this space
    s32 x, y;
    s16 w, h;

    PROJECT(pos, &g_MagicSpriteWork->x, g_MagicSpriteWork);
    if (g_MagicSpriteWork->flag & GTE_CLIP_FLAGS) {
        return buffer;
    }
    g_MagicSpriteWork->scale = (ReadGeomScreen() << 10) / g_MagicSpriteWork->otz;
    poly = buffer;
    quad = (ScaledQuad*)desc->frames->frames;
    for (i = 0; i < desc->frameIndex; i++) {
        quad = &FRAME(quad)->quads[FRAME(quad)->quadCount];
    }
    count = FRAME(quad)->quadCount;
    quad = FRAME(quad)->quads;
    for (i = 0; i < count; i++, quad++) {
        setlen(poly, 9);
        PRIM_WORD(poly->r0) = PRIM_WORD(desc->color);
        poly->clut = quad->clut;
        poly->tpage = quad->tpage;
        w = quad->w;
        h = quad->h;
        x = g_MagicSpriteWork->x + SCALED(quad->x, g_MagicSpriteWork);
        poly->x0 = poly->x2 = x;
        x += SCALED(w & 0xFF, g_MagicSpriteWork);
        poly->x3 = x;
        poly->x1 = x;
        y = g_MagicSpriteWork->y + SCALED(quad->y, g_MagicSpriteWork);
        poly->y0 = poly->y1 = y;
        y += SCALED(h & 0xFF, g_MagicSpriteWork);
        poly->y3 = y;
        poly->y2 = y;
        u = quad->u;
        poly->u0 = poly->u2 = u;
        poly->u1 = poly->u3 = u + (w >> 8);
        v = quad->v;
        poly->v0 = poly->v1 = v;
        poly->v2 = poly->v3 = v + (h >> 8);
        addPrim(&ot[g_MagicSpriteWork->otz >> (14 - otLen)], poly);
        poly++;
    }
    return poly;
}

// The same between two points: the left edge is placed from the first, the right one from the second, which also gives
// the depth and the size. Not used.
void* MagicAddBand(SVECTOR* from, SVECTOR* to, s32 scale, SpriteRenderDesc* desc, OT_TYPE** ot, s32 otLen,
                   void* buffer) {
    POLY_FT4* poly;
    ScaledQuad* quad;
    s32 count;
    s32 i;
    u8 u, v;
    VECTOR unused; // the original reserves this space
    s16 y;
    s16 w, h;

    PROJECT(from, &g_MagicBandWork->x0, g_MagicBandWork);
    if (g_MagicBandWork->flag & GTE_CLIP_FLAGS) {
        return buffer;
    }
    PROJECT(to, &g_MagicBandWork->x1, g_MagicBandWork);
    if (g_MagicBandWork->flag & GTE_CLIP_FLAGS) {
        return buffer;
    }
    g_MagicBandWork->scale = (ReadGeomScreen() << 10) / g_MagicBandWork->otz;
    poly = buffer;
    quad = (ScaledQuad*)desc->frames->frames;
    for (i = 0; i < desc->frameIndex; i++) {
        quad = &FRAME(quad)->quads[FRAME(quad)->quadCount];
    }
    count = FRAME(quad)->quadCount;
    quad = FRAME(quad)->quads;
    for (i = 0; i < count; i++, quad++) {
        setlen(poly, 9);
        PRIM_WORD(poly->r0) = PRIM_WORD(desc->color);
        poly->clut = quad->clut;
        poly->tpage = quad->tpage;
        w = quad->w;
        h = quad->h;
        poly->x0 = poly->x2 = g_MagicBandWork->x0 + SCALED(quad->x, g_MagicBandWork);
        poly->x1 = poly->x3 = g_MagicBandWork->x1 + SCALED(quad->x + (w & 0xFF), g_MagicBandWork);
        y = g_MagicBandWork->y0 + SCALED(quad->y, g_MagicBandWork);
        poly->y0 = y;
        y += SCALED(h & 0xFF, g_MagicBandWork);
        poly->y2 = y;
        y = g_MagicBandWork->y1 + SCALED(quad->y, g_MagicBandWork);
        poly->y1 = y;
        y += SCALED(h & 0xFF, g_MagicBandWork);
        poly->y3 = y;
        u = quad->u;
        poly->u0 = poly->u2 = u;
        poly->u1 = poly->u3 = u + (w >> 8);
        v = quad->v;
        poly->v0 = poly->v1 = v;
        poly->v2 = poly->v3 = v + (h >> 8);
        addPrim(&ot[g_MagicBandWork->otz >> (14 - otLen)], poly);
        poly++;
    }
    return poly;
}

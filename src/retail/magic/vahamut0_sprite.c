//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"
#include "scaled_quad.h"

// Draws one frame of a sprite animation with the matrix that is set, 32 units for each pixel. It sorts into the
// buckets of the current frame and does not look at ot or the flags of the quads.
void* MagicAddProjectedSprite(SpriteRenderDesc* desc, OT_TYPE* ot, s32 shift, POLY_FT4* prim) {
    ScaledQuad* quad = (ScaledQuad*)desc->frames->frames; // first the heads of the frames before
    s32 count;
    s32 otz;
    u16 width;
    u16 height;
    u16 uSize;
    u16 vSize;
    s32 i;

    for (i = 0; i < desc->frameIndex; i++) {
        quad = &FRAME(quad)->quads[FRAME(quad)->quadCount];
    }
    count = FRAME(quad)->quadCount;
    quad = FRAME(quad)->quads;
    g_MagicSpriteWork->corners[0].vz = g_MagicSpriteWork->corners[1].vz = g_MagicSpriteWork->corners[2].vz =
        g_MagicSpriteWork->corners[3].vz = 0;
    for (i = 0; i < count; i++, quad++) {
        u8 u;
        u8 v;

        width = quad->w;
        uSize = width >> 8;
        width &= 0xFF;
        height = quad->h;
        vSize = height >> 8;
        height &= 0xFF;
        g_MagicSpriteWork->corners[0].vx = g_MagicSpriteWork->corners[2].vx = quad->x << 5;
        g_MagicSpriteWork->corners[1].vx = g_MagicSpriteWork->corners[3].vx = (width + quad->x) << 5;
        g_MagicSpriteWork->corners[0].vy = g_MagicSpriteWork->corners[1].vy = quad->y << 5;
        g_MagicSpriteWork->corners[2].vy = g_MagicSpriteWork->corners[3].vy = (height + quad->y) << 5;
        otz =
            RotAverage4(&g_MagicSpriteWork->corners[0], &g_MagicSpriteWork->corners[1], &g_MagicSpriteWork->corners[2],
                        &g_MagicSpriteWork->corners[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                        (s32*)&prim->x3, &g_MagicSpriteWork->p, &g_MagicSpriteWork->flag);
        if (!(g_MagicSpriteWork->flag & GTE_CLIP_FLAGS)) {
            setlen(prim, 9);
            PRIM_WORD(prim->r0) = PRIM_WORD(desc->color);
            prim->clut = quad->clut;
            prim->tpage = quad->tpage;
            u = quad->u;
            prim->u0 = prim->u2 = u;
            prim->u1 = prim->u3 = uSize + u;
            v = quad->v;
            prim->v0 = prim->v1 = v;
            prim->v2 = prim->v3 = vSize + v;
            addPrim(&g_CurrentDb->ot[otz >> (14 - shift)], prim);
            prim++;
        }
    }
    return prim;
}

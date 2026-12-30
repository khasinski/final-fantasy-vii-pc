//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"
#include "effect_prims.h"

// One segment of a trail with a bright middle line between two edges. The nearer to the newest
// point, the more it takes on the far colour.
void MagicAddBladeSegment(TifaDrawCtx* ctx, s32 step, s32 count) {
    POLY_G4* prim;
    s32 edge;
    s32 prevEdge;
    s32 middle;
    s32 prevMiddle;
    s32 depth;
    s32 fade = 0x1000 / count * step;

    SetFarColor(ctx->u.trail[0].far.rgb.r, ctx->u.trail[0].far.rgb.g, ctx->u.trail[0].far.rgb.b);
    DpqColor(&ctx->u.trail[0].color.rgb, fade, &ctx->u.trail[0].cur.rgb);
    edge = ctx->u.trail[0].cur.word;
    prevEdge = ctx->u.trail[0].prev.word;
    SetFarColor(ctx->u.trail[1].far.rgb.r, ctx->u.trail[1].far.rgb.g, ctx->u.trail[1].far.rgb.b);
    DpqColor(&ctx->u.trail[1].color.rgb, fade, &ctx->u.trail[1].cur.rgb);
    middle = ctx->u.trail[1].cur.word;
    prevMiddle = ctx->u.trail[1].prev.word;

    prim = g_MagicPrimBuffer;
    depth = (ctx->otz + ctx->prevOtz) >> 3;
    PRIM_WORD(prim->x0) = ctx->sxy0;
    PRIM_WORD(prim->x1) = ctx->sxy2;
    PRIM_WORD(prim->x2) = ctx->prevSxy0;
    PRIM_WORD(prim->x3) = ctx->prevSxy2;
    PRIM_WORD(prim->r0) = edge;
    PRIM_WORD(prim->r1) = middle;
    PRIM_WORD(prim->r2) = prevEdge;
    PRIM_WORD(prim->r3) = prevMiddle;
    setlen(prim, 8);
    setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
    addPrim(&g_CurrentDb->ot[depth], prim);
    prim++;
    PRIM_WORD(prim->x0) = ctx->sxy2;
    PRIM_WORD(prim->x1) = ctx->sxy1;
    PRIM_WORD(prim->x2) = ctx->prevSxy2;
    PRIM_WORD(prim->x3) = ctx->prevSxy1;
    PRIM_WORD(prim->r0) = middle;
    PRIM_WORD(prim->r1) = edge;
    PRIM_WORD(prim->r2) = prevMiddle;
    PRIM_WORD(prim->r3) = prevEdge;
    setlen(prim, 8);
    setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
    addPrim(&g_CurrentDb->ot[depth], prim);
    prim++;
    g_MagicPrimBuffer = prim;
}

// The same for a trail without the middle line, in the colour of the edges. Nothing calls it.
void MagicAddRibbonSegment(TifaDrawCtx* ctx, s32 step, s32 count) {
    POLY_G4* prim;
    s32 color;
    s32 prevColor;
    s32 depth;
    s32 fade = 0x1000 / count * step;

    SetFarColor(ctx->u.trail[0].far.rgb.r, ctx->u.trail[0].far.rgb.g, ctx->u.trail[0].far.rgb.b);
    DpqColor(&ctx->u.trail[0].color.rgb, fade, &ctx->u.trail[0].cur.rgb);
    color = ctx->u.trail[0].cur.word;
    prevColor = ctx->u.trail[0].prev.word;

    prim = g_MagicPrimBuffer;
    depth = (ctx->otz + ctx->prevOtz) >> 3;
    PRIM_WORD(prim->x0) = ctx->sxy0;
    PRIM_WORD(prim->x1) = ctx->sxy1;
    PRIM_WORD(prim->x2) = ctx->prevSxy0;
    PRIM_WORD(prim->x3) = ctx->prevSxy1;
    PRIM_WORD(prim->r0) = color;
    PRIM_WORD(prim->r1) = color;
    PRIM_WORD(prim->r2) = prevColor;
    PRIM_WORD(prim->r3) = prevColor;
    setlen(prim, 8);
    setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
    addPrim(&g_CurrentDb->ot[depth], prim);
    prim++;
    g_MagicPrimBuffer = prim;
}

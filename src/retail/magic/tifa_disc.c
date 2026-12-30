//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"
#include "effect_prims.h"
#include <inline_c.h>

void MagicDrawDiscFan(TifaDrawCtx* ctx, s32 count, u32 centerColor, u32 edgeColor) {
    POLY_G3* prim;
    s32 i;

    ctx->center.vx = ctx->center.vy = ctx->center.vz = 0;
    gte_ldv0(&ctx->center);
    gte_rtps();
    gte_stsxy(&ctx->u.fan.centerSxy);
    gte_stszotz(&ctx->otz);

    prim = g_MagicPrimBuffer;
    gte_ldv0(&g_MagicCircleVerts[0]);
    gte_rtps();
    gte_stsxy(&ctx->u.fan.curOuterSxy);

    for (i = 1; i <= count; i++) {
        ctx->u.fan.prevOuterSxy = ctx->u.fan.curOuterSxy;
        gte_ldv0(&g_MagicCircleVerts[i == count ? 0 : i]);
        gte_rtps();
        gte_stsxy(&ctx->u.fan.curOuterSxy);

        PRIM_WORD(prim->x0) = ctx->u.fan.centerSxy;
        PRIM_WORD(prim->x1) = ctx->u.fan.curOuterSxy;
        PRIM_WORD(prim->x2) = ctx->u.fan.prevOuterSxy;
        setlen(prim, 6);
        PRIM_WORD(prim->r0) = centerColor;
        PRIM_WORD(prim->r1) = PRIM_WORD(prim->r2) = edgeColor;
        setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[ctx->otz >> 2], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
}

void MagicDrawRingQuad(TifaDrawCtx* ctx, s32 count, u32 outerColor, u32 innerColor) {
    POLY_G4* prim;
    s32 i;

    prim = g_MagicPrimBuffer;
    gte_ldv0(&g_MagicOuterRing[0]);
    gte_rtps();
    gte_stsxy(&ctx->u.fan.curOuterSxy);

    gte_ldv0(&g_MagicInnerRing[0]);
    gte_rtps();
    gte_stsxy(&ctx->u.fan.curInnerSxy);
    gte_stszotz(&ctx->otz);

    for (i = 1; i <= count; i++) {
        ctx->u.fan.prevOuterSxy = ctx->u.fan.curOuterSxy;
        ctx->u.fan.prevInnerSxy = ctx->u.fan.curInnerSxy;
        gte_ldv0(&g_MagicOuterRing[i == count ? 0 : i]);
        gte_rtps();
        gte_stsxy(&ctx->u.fan.curOuterSxy);

        gte_ldv0(&g_MagicInnerRing[i == count ? 0 : i]);
        gte_rtps();
        gte_stsxy(&ctx->u.fan.curInnerSxy);

        PRIM_WORD(prim->x0) = ctx->u.fan.prevOuterSxy;
        PRIM_WORD(prim->x1) = ctx->u.fan.curOuterSxy;
        PRIM_WORD(prim->x2) = ctx->u.fan.prevInnerSxy;
        PRIM_WORD(prim->x3) = ctx->u.fan.curInnerSxy;
        setlen(prim, 8);
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = outerColor;
        PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = innerColor;
        setcode(prim, PRIM_POLY_G4 | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[ctx->otz >> 2], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
}

void MagicBuildCircle(s32 count, s32 radius) {
    s32 i;
    s32 step = 0x1000 / count;

    for (i = 0; i < count; i++) {
        g_MagicCircleVerts[i].vx = (radius * rcos(i * step)) >> 12;
        g_MagicCircleVerts[i].vy = (radius * rsin(i * step)) >> 12;
        g_MagicCircleVerts[i].vz = 0;
    }
}

void MagicBuildCircleTo(s32 count, s32 radius, SVECTOR* out) {
    s32 i;
    s32 step = 0x1000 / count;

    for (i = 0; i < count; i++) {
        out[i].vx = (radius * rcos(i * step)) >> 12;
        out[i].vy = (radius * rsin(i * step)) >> 12;
        out[i].vz = 0;
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"
#include <inline_c.h>

// The quads between two neighbouring points of a trail. All of them fade towards the far colour with
// the distance from the oldest point. The casts: the context keeps its colours as words, which are copied at once.
#define FADE_ALONG(level, color, far, out)                                                                             \
    SetFarColor(((CVECTOR*)&(far))->r, ((CVECTOR*)&(far))->g, ((CVECTOR*)&(far))->b);                                  \
    DpqColor((CVECTOR*)&(color), (level), (CVECTOR*)&(out))

#define SET_SEGMENT(prim, xyA, xyB, lastA, lastB, colorA, colorB, lastColorA, lastColorB)                              \
    PRIM_WORD(prim->x0) = xyA;                                                                                         \
    PRIM_WORD(prim->x1) = xyB;                                                                                         \
    PRIM_WORD(prim->x2) = lastA;                                                                                       \
    PRIM_WORD(prim->x3) = lastB;                                                                                       \
    PRIM_WORD(prim->r0) = colorA;                                                                                      \
    PRIM_WORD(prim->r1) = colorB;                                                                                      \
    PRIM_WORD(prim->r2) = lastColorA;                                                                                  \
    PRIM_WORD(prim->r3) = lastColorB;                                                                                  \
    setPolyG4(prim);                                                                                                   \
    setSemiTrans(prim, 1)

// One quad with an own colour for each of its edges.
void MagicAddWaveSegment(HadesDrawCtx* ctx, s32 step, s32 count) {
    s32 level = 0x1000 / count * step;
    s32 color;
    s32 lastColor;
    s32 color2;
    s32 lastColor2;
    s32 depth;
    POLY_G4* prim;

    FADE_ALONG(level, ctx->color, ctx->farColor, ctx->shaded);
    color = ctx->shaded;
    lastColor = ctx->prevShaded;
    FADE_ALONG(level, ctx->color2, ctx->farColor2, ctx->shaded2);
    prim = g_BattlePrim;
    color2 = ctx->shaded2;
    lastColor2 = ctx->prevShaded2;
    depth = (ctx->otz + ctx->prevOtz) >> 3;
    if (depth > 0) {
        SET_SEGMENT(prim, ctx->sxy[0], ctx->sxy[1], ctx->prevSxy[0], ctx->prevSxy[1], color, color2, lastColor,
                    lastColor2);
        addPrim(&g_CurrentDb->ot[depth], prim);
        prim++;
    }
    g_BattlePrim = prim;
}

// The wall between two rings of points.
void MagicAddTubeSegment(HadesDrawCtx* ctx, s32 step, s32 count, s32 sides) {
    s32 i = 0x1000 / count * step; // the level first, then the side
    s32 color;
    s32 lastColor;
    s32 depth;
    s32 next;
    POLY_G4* prim;

    FADE_ALONG(i, ctx->color, ctx->farColor, ctx->shaded);
    prim = g_BattlePrim;
    color = ctx->shaded;
    lastColor = ctx->prevShaded;
    for (i = 0; i < sides; i++) {
        next = i + 1;
        if (next >= sides) {
            next = 0;
        }
        depth = (g_MagicCircleVerts[i].pad + g_MagicCircleVerts[next].pad) >> 3;
        if (depth > 0) {
            SET_SEGMENT(prim, g_MagicCircleSxy[i], g_MagicCircleSxy[next], g_MagicPrevCircleSxy[i],
                        g_MagicPrevCircleSxy[next], color, color, lastColor, lastColor);
            addPrim(&g_CurrentDb->ot[depth], prim);
            prim++;
        }
    }
    g_BattlePrim = prim;
}

// Two quads that share the edge in the middle.
void MagicAddCrestSegment(HadesDrawCtx* ctx, s32 step, s32 count) {
    s32 level = 0x1000 / count * step;
    s32 color;
    s32 lastColor;
    s32 color2;
    s32 lastColor2;
    s32 depth;
    POLY_G4* prim;

    FADE_ALONG(level, ctx->color, ctx->farColor, ctx->shaded);
    color = ctx->shaded;
    lastColor = ctx->prevShaded;
    FADE_ALONG(level, ctx->color2, ctx->farColor2, ctx->shaded2);
    prim = g_BattlePrim;
    color2 = ctx->shaded2;
    lastColor2 = ctx->prevShaded2;
    depth = (ctx->otz + ctx->prevOtz) >> 3;
    if (depth > 0) {
        SET_SEGMENT(prim, ctx->sxy[0], ctx->sxy[2], ctx->prevSxy[0], ctx->prevSxy[2], color, color2, lastColor,
                    lastColor2);
        addPrim(&g_CurrentDb->ot[depth], prim);
        prim++;
        SET_SEGMENT(prim, ctx->sxy[2], ctx->sxy[1], ctx->prevSxy[2], ctx->prevSxy[1], color2, color, lastColor2,
                    lastColor);
        addPrim(&g_CurrentDb->ot[depth], prim);
        prim++;
    }
    g_BattlePrim = prim;
}

// One quad with the same colour at both of its edges.
void MagicAddRibbonSegment(HadesDrawCtx* ctx, s32 step, s32 count) {
    s32 level = 0x1000 / count * step;
    s32 color;
    s32 lastColor;
    s32 depth;
    POLY_G4* prim;

    FADE_ALONG(level, ctx->color, ctx->farColor, ctx->shaded);
    prim = g_BattlePrim;
    color = ctx->shaded;
    lastColor = ctx->prevShaded;
    depth = (ctx->otz + ctx->prevOtz) >> 3;
    if (depth > 0) {
        SET_SEGMENT(prim, ctx->sxy[0], ctx->sxy[1], ctx->prevSxy[0], ctx->prevSxy[1], color, color, lastColor,
                    lastColor);
        addPrim(&g_CurrentDb->ot[depth], prim);
        prim++;
    }
    g_BattlePrim = prim;
}

// Nothing calls it.
void MagicAddLine(SVECTOR* from, SVECTOR* to, s32 color) {
    LINE_G2* prim = g_BattlePrim;
    s32 depthCue;
    s32 flag;
    s32 depth;

    depth = RotTransPers(from, (s32*)&prim->x0, &depthCue, &flag);
    RotTransPers(to, (s32*)&prim->x1, &depthCue, &flag);
    PRIM_WORD(prim->r0) = color;
    PRIM_WORD(prim->r1) = color;
    setLineG2(prim);
    setSemiTrans(prim, 1);
    addPrim(&g_CurrentDb->ot[depth >> 2], prim);
    prim++;
    g_BattlePrim = prim;
}

// Three points on the screen; the depth is that of the last one.
void MagicProjectTri(HadesDrawCtx* ctx, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2) {
    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stsxy3(&ctx->sxy[0], &ctx->sxy[1], &ctx->sxy[2]);
    gte_stszotz(&ctx->otz);
}

// The points of the circle on the screen, each with its depth.
void MagicProjectRingVerts(HadesDrawCtx* ctx, s32 count) {
    s32 i;

    gte_ldv0(&g_MagicCircleVerts[0]);
    gte_rtps();
    gte_stsxy(&g_MagicCircleSxy[0]);
    gte_stszotz(&ctx->otz);
    for (i = 1; i < count; i++) {
        gte_ldv0(&g_MagicCircleVerts[i]);
        gte_rtps();
        g_MagicCircleVerts[i - 1].pad = ctx->otz;
        gte_stsxy(&g_MagicCircleSxy[i]);
        gte_stszotz(&ctx->otz);
    }
    g_MagicCircleVerts[i - 1].pad = ctx->otz;
}

// A level circle around "center".
void MagicBuildCircleVerts(HadesDrawCtx* ctx, SVECTOR* center, s32 count, s32 radius) {
    s32 i;
    s32 step = 0x1000 / count;

    ctx->edge[0].vx = ctx->edge[0].vy = 0;
    ctx->edge[0].vz = radius;
    ctx->rot.vx = ctx->rot.vy = ctx->rot.vz = 0;
    for (i = 0; i < count; i++) {
        ctx->rot.vy += step;
        RotMatrix(&ctx->rot, &ctx->mat);
        ApplyMatrixSV(&ctx->mat, &ctx->edge[0], &ctx->edge[1]);
        g_MagicCircleVerts[i].vx = center->vx + ctx->edge[1].vx;
        g_MagicCircleVerts[i].vy = center->vy + ctx->edge[1].vy;
        g_MagicCircleVerts[i].vz = center->vz + ctx->edge[1].vz;
    }
}

// Nothing calls it: each part clears its own trail.
void MagicInitRingBufs(void) {
    s32 i;
    s32 j;

    for (i = 0; i < HADES_RIBBON_COUNT; i++) {
        g_MagicRingBufs[i].head = g_MagicRingBufs[i].tail = g_MagicRingBufs[i].count = g_MagicRingBufs[i].capacity = 0;
        g_MagicRingBufs[i].lastHead = -1;
        for (j = HADES_RIBBON_POINTS - 1; j >= 0; j--) {
            g_MagicRingBufs[i].entries[j] = NULL;
        }
    }
}

// Adds the newest point of a trail. When the buffer is full, the oldest one makes room.
void MagicPushTrailPoint(HadesRingBuf* trail, SVECTOR* point) {
    s32 tail = trail->tail;
    s32 last = trail->head;
    s32 count = trail->count;
    s32 head;
    s32 capacity;

    trail->lastHead = last;
    head = last;
    capacity = trail->capacity;
    trail->entries[head++] = point;
    count++;
    if (head >= capacity) {
        head = 0;
    }
    if (count >= capacity) {
        count = capacity;
    }
    if (head == tail) {
        tail++;
        count--;
        if (tail >= capacity) {
            tail = 0;
        }
    }
    trail->head = head;
    trail->tail = tail;
    trail->count = count;
    trail->capacity = capacity;
}

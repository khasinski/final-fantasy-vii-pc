//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

#define TUBE_SIDES 32
#define TRAIL_FRAMES 40
#define CREST_RIBBON_HALF_HEIGHT 180
#define CREST_WIDTH 100 // from the ribbon outwards
#define RIBBON_HALF_WIDTH 300

// Nothing starts the three trails of this file: they are left over in the original. The colours are 0xBBGGRR.

// A point of a trail at a distance from the middle, in the direction of the matrix of the context.
#define PLACE_ON_CIRCLE(ctx, slot, point, distance)                                                                    \
    (ctx)->v[0].vx = 0;                                                                                                \
    (ctx)->v[0].vy = 0;                                                                                                \
    (ctx)->v[0].vz = (distance);                                                                                       \
    ApplyMatrixSV(&(ctx)->mat, &(ctx)->v[0], &(ctx)->v[0]);                                                            \
    (point)->vx = (slot)->pos.vx + (ctx)->v[0].vx;                                                                     \
    (point)->vy = (slot)->pos.vy + (ctx)->v[0].vy;                                                                     \
    (point)->vz = (slot)->pos.vz + (ctx)->v[0].vz

// Projects the upper and the lower edge of a ribbon and its crest.
#define PROJECT_CREST_POINT(ctx, point, crestPoint)                                                                    \
    (ctx)->v[2] = *(point);                                                                                            \
    (ctx)->edge[0].vx = (ctx)->v[2].vx;                                                                                \
    (ctx)->edge[0].vy = (ctx)->v[2].vy - CREST_RIBBON_HALF_HEIGHT;                                                     \
    (ctx)->edge[0].vz = (ctx)->v[2].vz;                                                                                \
    (ctx)->edge[1].vx = (ctx)->v[2].vx;                                                                                \
    (ctx)->edge[1].vy = (ctx)->v[2].vy + CREST_RIBBON_HALF_HEIGHT;                                                     \
    (ctx)->edge[1].vz = (ctx)->v[2].vz;                                                                                \
    (ctx)->edge[2] = *(crestPoint);                                                                                    \
    MagicProjectTri(ctx, &(ctx)->edge[0], &(ctx)->edge[1], &(ctx)->edge[2])

// An upright tube along the way of a point that moves up or down by `rise`.
void MagicUpdateTubeTrail(void) {
    HadesTrailEffect* slot = &CURRENT_EFFECT->trail;
    HadesDrawCtx* ctx = SCRATCHPAD;
    HadesRingBuf* trail = &g_MagicRingBufs[slot->index];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 read;
    s32 next;
    s32 step;
    s32 i;

    if (!g_BattlePaused) {
        points[trail->head] = slot->pos;
        MagicPushTrailPoint(trail, &points[trail->head]);
    }
    if (slot->frame == 0) {
        slot->frame++;
        return;
    }
    ctx->farColor = 0x400202;
    ctx->color = ctx->shaded = 0x787878;
    read = trail->tail;
    count = trail->count - 1;
    ctx->v[2] = *trail->entries[read];
    MagicBuildCircleVerts(ctx, &ctx->v[2], TUBE_SIDES, slot->radius);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    MagicProjectRingVerts(ctx, TUBE_SIDES);
    for (step = 1; step <= count; step++) {
        TRAIL_STEP(trail, read, next);
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        ctx->v[2] = *trail->entries[next];
        for (i = 0; i < TUBE_SIDES; i++) {
            g_MagicPrevCircleSxy[i] = g_MagicCircleSxy[i];
            g_MagicCircleVerts[i].vy = ctx->v[2].vy;
        }
        MagicProjectRingVerts(ctx, TUBE_SIDES);
        MagicAddTubeSegment(ctx, step, count, TUBE_SIDES);
        read++;
    }
    if (slot->frame >= TRAIL_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->pos.vy += slot->rise;
        slot->frame++;
    }
}

// A ribbon with a crest on its outer side, around the middle.
void MagicUpdateCrestTrail(void) {
    HadesTrailEffect* slot = &CURRENT_EFFECT->trail;
    HadesDrawCtx* ctx = SCRATCHPAD;
    HadesRingBuf* trail = &g_MagicRingBufs[slot->index];
    HadesRingBuf* crest = &g_MagicRingBufs[slot->index + 1];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 read;
    s32 next;
    s32 step;

    ctx->rot.vx = 0;
    ctx->rot.vy = slot->angle;
    ctx->rot.vz = 0;
    RotMatrix(&ctx->rot, &ctx->mat);
    if (!g_BattlePaused) {
        PLACE_ON_CIRCLE(ctx, slot, &points[trail->head], -slot->radius);
        MagicPushTrailPoint(trail, &points[trail->head]);
        // A bug of the original: this writes to the next place of the ribbon, but the crest takes the place at its own
        // head. With equal heads that is the point of the ribbon, so the crest does not stand out.
        PLACE_ON_CIRCLE(ctx, slot, &points[trail->head], -slot->radius - CREST_WIDTH);
        MagicPushTrailPoint(crest, &points[crest->head]);
    }
    if (slot->frame == 0) {
        slot->frame++;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    ctx->farColor = 0x301818;
    ctx->color = ctx->shaded = 0x100202;
    ctx->farColor2 = 0x787878;
    ctx->color2 = ctx->shaded2 = 0x480202;
    read = trail->tail;
    count = trail->count - 1;
    PROJECT_CREST_POINT(ctx, trail->entries[read], crest->entries[read]);
    for (step = 1; step <= count; step++) {
        TRAIL_STEP(trail, read, next);
        ctx->prevSxy[0] = ctx->sxy[0];
        ctx->prevSxy[1] = ctx->sxy[1];
        ctx->prevSxy[2] = ctx->sxy[2];
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        ctx->prevShaded2 = ctx->shaded2;
        PROJECT_CREST_POINT(ctx, trail->entries[next], crest->entries[next]);
        MagicAddCrestSegment(ctx, step, count);
        read++;
    }
    if (slot->frame >= TRAIL_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->angle += slot->angleStep;
        slot->frame++;
    }
}

// A flat upright ribbon beside the middle, along the way of a point that moves up or down by `rise`.
void MagicUpdateRibbonTrail(void) {
    HadesTrailEffect* slot = &CURRENT_EFFECT->trail;
    HadesDrawCtx* ctx = SCRATCHPAD;
    HadesRingBuf* trail = &g_MagicRingBufs[slot->index];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 read;
    s32 next;
    s32 step;

    ctx->rot.vx = 0;
    ctx->rot.vy = slot->angle;
    ctx->rot.vz = 0;
    RotMatrix(&ctx->rot, &ctx->mat);
    if (!g_BattlePaused) {
        PLACE_ON_CIRCLE(ctx, slot, &points[trail->head], -slot->radius);
        MagicPushTrailPoint(trail, &points[trail->head]);
    }
    if (slot->frame == 0) {
        slot->frame++;
        return;
    }
    ctx->v[0].vx = -RIBBON_HALF_WIDTH;
    ctx->v[0].vy = 0;
    ctx->v[0].vz = 0;
    ctx->v[1].vx = RIBBON_HALF_WIDTH;
    ctx->v[1].vy = 0;
    ctx->v[1].vz = 0;
    ApplyMatrixSV(&ctx->mat, &ctx->v[0], &ctx->v[0]);
    ApplyMatrixSV(&ctx->mat, &ctx->v[1], &ctx->v[1]);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    ctx->farColor = 0x400202;
    ctx->color = ctx->shaded = 0x787878;
    read = trail->tail;
    count = trail->count - 1;
    PROJECT_RIBBON_POINT(ctx, trail->entries[read]);
    for (step = 1; step <= count; step++) {
        TRAIL_STEP(trail, read, next);
        ctx->prevSxy[0] = ctx->sxy[0];
        ctx->prevSxy[1] = ctx->sxy[1];
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        PROJECT_RIBBON_POINT(ctx, trail->entries[next]);
        MagicAddRibbonSegment(ctx, step, count);
        read++;
    }
    if (slot->frame >= TRAIL_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->pos.vy += slot->rise;
        slot->frame++;
    }
}

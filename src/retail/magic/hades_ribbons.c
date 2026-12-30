//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

extern CVECTOR g_MagicRingBaseColor;
extern CVECTOR g_MagicRingFadeColor;
extern CVECTOR g_MagicRingColor;
extern CVECTOR g_MagicRingFarColor;

// Places in a trail: one of them always stays empty
#define RIBBON_POINTS 14
#define LIGHT_RING_POINTS 5

#define LIGHT_RING (HADES_RIBBON_COUNT - 1) // its trail: the last one, the ribbons take the others
#define LIGHT_RING_SIDES 32
#define LIGHT_RING_RADIUS 3000

// Frames of the two spawners
#define RIBBONS_FIRST_FRAME 2
#define RIBBONS_LAST_FRAME 18
#define RIBBONS_PER_FRAME 5 // at most
#define LIGHT_RING_FRAME 8

// The light ring waits, rises, turns white at the top, too, stays and fades.
#define RING_WAIT_FRAMES 2
#define RING_RISE_FRAMES 3
#define RING_WHITE_FRAMES 8
#define RING_STAY_FRAMES 6
#define RING_FADE_FRAMES 10

// A ribbon of light that stands upright on the disc, at its full height at once and widest in the middle of its life.
void MagicUpdateRibbon(void) {
    HadesRibbonEffect* slot = &CURRENT_EFFECT->ribbon;
    HadesDrawCtx* ctx = SCRATCHPAD;
    HadesRingBuf* ring = &g_MagicRingBufs[slot->index];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 i;
    s32 step;
    s32 next;

    ctx->rot.vx = 0;
    ctx->rot.vy = slot->angle;
    ctx->rot.vz = 0;
    RotMatrix(&ctx->rot, &ctx->mat);
    if (slot->frame == 0) {
        ctx->v[0].vx = 0;
        ctx->v[0].vy = 0;
        ctx->v[0].vz = -slot->distance;
        ApplyMatrixSV(&ctx->mat, &ctx->v[0], &ctx->v[0]);
        ctx->v[0].vx += slot->pos.vx;
        ctx->v[0].vy += slot->pos.vy;
        ctx->v[0].vz += slot->pos.vz;
        for (i = 0; i < ring->capacity - 1; i++) {
            points[ring->head].vx = ctx->v[0].vx;
            points[ring->head].vy = ctx->v[0].vy;
            points[ring->head].vz = ctx->v[0].vz;
            MagicPushTrailPoint(ring, &points[ring->head]);
            ctx->v[0].vy += slot->rise;
        }
    }

    ctx->v[0].vx = -(slot->width >> 1);
    ctx->v[0].vy = 0;
    ctx->v[0].vz = 0;
    ctx->v[1].vx = slot->width >> 1;
    ctx->v[1].vy = 0;
    ctx->v[1].vz = 0;
    ApplyMatrixSV(&ctx->mat, &ctx->v[0], &ctx->v[0]);
    ApplyMatrixSV(&ctx->mat, &ctx->v[1], &ctx->v[1]);
    SetRotMatrix(&g_MagicWorldMat);
    SetTransMatrix(&g_MagicDiscWorldMat);
    ctx->farColor = g_MagicRibbonFarColor;
    ctx->color = ctx->shaded = g_MagicRibbonColor;
    i = ring->tail;
    count = ring->count - 1;
    PROJECT_RIBBON_POINT(ctx, ring->entries[i]);
    for (step = 1; step <= count; step++) {
        TRAIL_STEP(ring, i, next);
        ctx->prevSxy[0] = ctx->sxy[0];
        ctx->prevSxy[1] = ctx->sxy[1];
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        PROJECT_RIBBON_POINT(ctx, ring->entries[next]);
        MagicAddRibbonSegment(ctx, step, count);
        i++;
    }

    if (slot->frame >= slot->lifetime - 1) {
        slot->startFrame = EFFECT_DONE;
        // Original bug: the count is also the index of the next ribbon, so it can get the trail of one still alive.
        g_MagicRibbonCount--;
    }
    if (!g_BattlePaused) {
        if (slot->frame < slot->lifetime / 2) {
            slot->width += slot->widthStep;
        } else {
            slot->width -= slot->widthStep;
        }
        slot->frame++;
    }
}

// Starts more and more ribbons, up to five a frame, around the place where Hades appears.
void MagicSpawnRibbons(void) {
    HadesRibbonEffect* slot;
    HadesRibbonEffect* child;
    s32 count;
    s32 i;
    s32 value;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->ribbon;
        if (slot->frame == 0) {
            slot->lifetime = 1;
        }
        if (slot->frame >= RIBBONS_FIRST_FRAME && slot->frame <= RIBBONS_LAST_FRAME) {
            count = slot->lifetime;
            if (slot->frame % 3 == 0) {
                slot->lifetime++;
            }
            if (count > RIBBONS_PER_FRAME) {
                count = RIBBONS_PER_FRAME;
            }
            for (i = 0; i < count; i++) {
                if (g_MagicRibbonCount >= LIGHT_RING) {
                    break;
                }
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRibbon)].ribbon;
                child->pos.vx = child->pos.vz = 0;
                child->pos.vy = 0;
                child->angle = rand() % 2048 + g_MagicRibbonCount * 300;
                value = rand() % 370 + 130 + slot->frame;
                child->width = child->widthStep = value / 2;
                child->distance = rand() % 1250 + 1550;
                child->rise = -(rand() % 250 + 250);
                child->index = g_MagicRibbonCount;
                value = rand();
                child->lifetime = value % 4 + 4;
                g_MagicRingBufs[g_MagicRibbonCount].head = g_MagicRingBufs[g_MagicRibbonCount].tail =
                    g_MagicRingBufs[g_MagicRibbonCount].count = 0;
                g_MagicRingBufs[g_MagicRibbonCount].capacity = RIBBON_POINTS;
                g_MagicRibbonCount++;
            }
        }
        if (slot->frame >= RIBBONS_LAST_FRAME) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// The ring of light that goes up around Hades. It is white at the bottom, turns white at the top and then fades.
void MagicUpdateLightRing(void) {
    HadesRibbonEffect* slot = &CURRENT_EFFECT->ribbon;
    HadesDrawCtx* ctx = SCRATCHPAD;
    HadesRingBuf* ring = &g_MagicRingBufs[slot->index];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 i;
    s32 j;
    s32 cur;
    s32 next;
    s32 frame;
    s32 fade;

    if (!g_BattlePaused &&
        (slot->frame == 0 || (slot->frame >= RING_WAIT_FRAMES && slot->frame < RING_WAIT_FRAMES + RING_RISE_FRAMES))) {
        points[ring->head] = slot->pos;
        MagicPushTrailPoint(ring, &points[ring->head]);
    }
    if (slot->frame == 0) {
        slot->frame++;
        return;
    }

    ctx->farColor = PRIM_WORD(g_MagicRingFarColor);
    ctx->color = ctx->shaded = PRIM_WORD(g_MagicRingColor);
    cur = ring->tail;
    count = ring->count - 1;
    ctx->v[2] = *ring->entries[cur];
    MagicBuildCircleVerts(ctx, &ctx->v[2], LIGHT_RING_SIDES, LIGHT_RING_RADIUS);
    SetRotMatrix(&g_MagicWorldMat);
    SetTransMatrix(&g_MagicDiscWorldMat);
    MagicProjectRingVerts(ctx, LIGHT_RING_SIDES);
    for (i = 1; i <= count; i++) {
        TRAIL_STEP(ring, cur, next);
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        ctx->v[2] = *ring->entries[next];
        for (j = 0; j < LIGHT_RING_SIDES; j++) {
            g_MagicPrevCircleSxy[j] = g_MagicCircleSxy[j];
            g_MagicCircleVerts[j].vy = ctx->v[2].vy;
        }
        MagicProjectRingVerts(ctx, LIGHT_RING_SIDES);
        MagicAddTubeSegment(ctx, i, count, LIGHT_RING_SIDES);
        cur++;
    }

    if (!g_BattlePaused) {
        frame = slot->frame;
        if (frame >= RING_WAIT_FRAMES) {
            frame -= RING_WAIT_FRAMES;
            if (frame < RING_RISE_FRAMES) {
                slot->pos.vy += slot->rise;
            } else {
                frame -= RING_RISE_FRAMES;
                if (frame < RING_WHITE_FRAMES) {
                    fade = (frame + 1) * 0x1000 / RING_WHITE_FRAMES;
                    if (fade > 0x1000) {
                        fade = 0x1000;
                    }
                    SetFarColor(g_MagicRingBaseColor.r, g_MagicRingBaseColor.g, g_MagicRingBaseColor.b);
                    DpqColor(&g_MagicRingFadeColor, fade, &g_MagicRingFarColor);
                } else {
                    frame -= RING_WHITE_FRAMES;
                    if (frame < RING_STAY_FRAMES) {
                        g_MagicRingFadeColor = g_MagicRingBaseColor;
                    } else {
                        frame -= RING_STAY_FRAMES;
                        if (frame < RING_FADE_FRAMES) {
                            fade = frame * (0x1000 / RING_FADE_FRAMES);
                            SetFarColor(0, 0, 0);
                            DpqColor(&g_MagicRingBaseColor, fade, &g_MagicRingColor);
                            DpqColor(&g_MagicRingFadeColor, fade, &g_MagicRingFarColor);
                        } else {
                            slot->startFrame = EFFECT_DONE;
                        }
                    }
                }
            }
        }
        slot->frame++;
    }
}

// Starts the ring of light once.
void MagicSpawnLightRing(void) {
    HadesRibbonEffect* slot;
    HadesRibbonEffect* child;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->ribbon;
        if (slot->frame == LIGHT_RING_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLightRing)].ribbon;
            child->rise = -3400;
            child->pos.vx = child->pos.vz = 0;
            child->pos.vy = 0;
            child->index = LIGHT_RING;
            g_MagicRingBufs[LIGHT_RING].head = g_MagicRingBufs[LIGHT_RING].tail = g_MagicRingBufs[LIGHT_RING].count = 0;
            g_MagicRingBufs[LIGHT_RING].capacity = LIGHT_RING_POINTS;
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

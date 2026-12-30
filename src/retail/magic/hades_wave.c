//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

#define WAVE_HEIGHT 1000
#define WAVE_RADIUS 3000
#define WAVE_POINTS 44
#define WAVE_FRAMES 60
#define WAVE_SHRINK 40 // the frame from which the end catches up
#define WAVE_SPEED 80

extern s32 g_MagicWaveAngles[WAVE_COUNT];

// A curtain of light that runs round the scene. From WAVE_SHRINK on, its end catches up with it.
void MagicUpdateWave(void) {
    HadesWaveEffect* slot = &CURRENT_EFFECT->wave;
    HadesDrawCtx* ctx = SCRATCHPAD;
    s32 index = slot->index;
    HadesRingBuf* trail = &g_MagicRingBufs[slot->index];
    SVECTOR* points = g_MagicRingPoints[slot->index];
    s32 count;
    s32 read;
    s32 next;
    s32 step;

    ctx->rot.vx = 0;
    ctx->rot.vy = g_MagicWaveAngles[index] + slot->angle;
    ctx->rot.vz = 0;
    RotMatrix(&ctx->rot, &ctx->mat);
    if (!g_BattlePaused) {
        ctx->v[0].vx = 0;
        ctx->v[0].vy = 0;
        ctx->v[0].vz = -WAVE_RADIUS;
        ApplyMatrixSV(&ctx->mat, &ctx->v[0], &points[trail->head]);
        MagicPushTrailPoint(trail, &points[trail->head]);
    }
    if (slot->frame == 0) {
        slot->frame++;
        return;
    }
    SetRotMatrix(&g_MagicWorldMat);
    SetTransMatrix(&g_MagicWorldMat);
    ctx->farColor = g_MagicWaveColors.farColor;
    ctx->color = ctx->shaded = g_MagicWaveColors.color;
    ctx->farColor2 = g_MagicWaveColors.farColor2;
    ctx->color2 = ctx->shaded2 = g_MagicWaveColors.color2;
    read = trail->tail;
    count = trail->count - 1;
    ctx->edge[0] = *trail->entries[read];
    ctx->edge[1].vx = ctx->edge[0].vx;
    ctx->edge[1].vy = ctx->edge[0].vy - WAVE_HEIGHT;
    ctx->edge[1].vz = ctx->edge[0].vz;
    MagicProjectTri(ctx, &ctx->edge[0], &ctx->edge[1], &ctx->edge[0]);
    for (step = 1; step <= count; step++) {
        TRAIL_STEP(trail, read, next);
        ctx->prevSxy[0] = ctx->sxy[0];
        ctx->prevSxy[1] = ctx->sxy[1];
        ctx->prevOtz = ctx->otz;
        ctx->prevShaded = ctx->shaded;
        ctx->prevShaded2 = ctx->shaded2;
        ctx->edge[0] = *trail->entries[next];
        ctx->edge[1].vx = ctx->edge[0].vx;
        ctx->edge[1].vy = ctx->edge[0].vy - WAVE_HEIGHT;
        ctx->edge[1].vz = ctx->edge[0].vz;
        MagicProjectTri(ctx, &ctx->edge[0], &ctx->edge[1], &ctx->edge[0]);
        MagicAddWaveSegment(ctx, step, count);
        read++;
    }
    if (slot->frame >= WAVE_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (slot->frame >= WAVE_SHRINK) {
            for (read = 0; read < 2; read++) {
                trail->tail++;
                if (trail->tail >= trail->capacity) {
                    trail->tail = 0;
                }
                trail->count--;
                if (trail->count < 3) {
                    slot->startFrame = EFFECT_DONE;
                    break;
                }
            }
        }
        slot->angle += WAVE_SPEED;
        slot->frame++;
    }
}

void MagicSpawnWaves(void) {
    EffectSlot* slot;
    HadesWaveEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        for (i = 0; i < WAVE_COUNT; i++) {
            if (slot->frame == g_MagicWaveFrames[i]) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWave)].wave;
                child->angle = 0;
                child->index = i;
                g_MagicRingBufs[i].head = g_MagicRingBufs[i].tail = g_MagicRingBufs[i].count = 0;
                g_MagicRingBufs[i].capacity = WAVE_POINTS;
            }
        }
        if (slot->frame >= g_MagicWaveFrames[WAVE_COUNT - 1]) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

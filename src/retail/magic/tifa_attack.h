#ifndef RETAIL_MAGIC_TIFA_ATTACK_H
#define RETAIL_MAGIC_TIFA_ATTACK_H

#include "tifa.h"

#define SPARK_COUNT 100
#define ROCK_MODELS 3

extern s32 g_MagicRockSizes[ROCK_MODELS];
extern s32 g_MagicRockScales[ROCK_MODELS];

void MagicDrawHitSparks(void);
void MagicDrawHitRay(void);
void MagicDrawSweepTrail(void);
void MagicDrawSomersaultTrail(void);
void MagicDrawWaterkickTrail(void);

// Takes the next trail and empties it.
static inline void MagicNewTrail(s32 length) {
    s32 trail = g_MagicNextTrail;

    g_MagicTrails[trail].write = g_MagicTrails[trail].read = g_MagicTrails[trail].count = 0;
    g_MagicTrails[trail].length = length;
    if (++g_MagicNextTrail >= TRAIL_COUNT) {
        g_MagicNextTrail = 0;
    }
}

// Draws the trail from its oldest to its newest points.
static inline void MagicDrawTrail(TifaDrawCtx* ctx, MagicTrail* middle, MagicTrail* left, MagicTrail* right) {
    s32 i;
    s32 next;
    s32 step;
    s32 count;

    ctx->u.trail[0].far.word = 0x201010;
    ctx->u.trail[0].color.word = ctx->u.trail[0].cur.word = 0x60000;
    ctx->u.trail[1].far.word = 0x785858;
    ctx->u.trail[1].color.word = ctx->u.trail[1].cur.word = 0x280202;
    i = middle->read;
    count = middle->count - 1;
    MagicProjectTri(ctx, left->points[i], right->points[i], middle->points[i]);
    for (step = 1; step <= count; step++) {
        if (i >= middle->length) {
            i = 0;
        }
        next = i + 1;
        if (next >= middle->length) {
            next = 0;
        }
        ctx->prevSxy0 = ctx->sxy0;
        ctx->prevSxy1 = ctx->sxy1;
        ctx->prevSxy2 = ctx->sxy2;
        ctx->prevOtz = ctx->otz;
        ctx->u.trail[0].prev = ctx->u.trail[0].cur;
        ctx->u.trail[1].prev = ctx->u.trail[1].cur;
        MagicProjectTri(ctx, left->points[next], right->points[next], middle->points[next]);
        MagicAddBladeSegment(ctx, step, count);
        i++;
    }
}

// Takes the oldest point of each line away.
static inline void MagicShortenTrail(MagicTrail* middle, MagicTrail* left, MagicTrail* right) {
    middle->read++;
    left->read++;
    right->read++;
    middle->count--;
    left->count--;
    right->count--;
    if (middle->read >= middle->length) {
        middle->read = left->read = right->read = 0;
    }
}

void MagicRenderGround(RECT* source, RECT* area);
void MagicDrawChargeLine(void);
void MagicDrawDebrisRock(void);
void MagicDrawFinalHeavenTrail(void);
void MagicDrawGlint(void);
void MagicDrawHeavenPillar(void);
void MagicDrawHeavenRing(void);
void MagicTifaChargeOrb(void);
void MagicTifaHeavenTarget(void);

#endif

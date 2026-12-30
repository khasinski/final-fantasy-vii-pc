//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"

// The kicking foot sweeps over the ground about the standing foot.
void MagicDrawWaterkickTrail(void) {
    TifaDrawCtx* ctx = TIFA_CTX;
    TifaTrailEffect* effect = &CURRENT_EFFECT->trail;
    MagicTrail* middle = &g_MagicTrails[effect->trail];
    MagicTrail* left = &g_MagicTrails[effect->trail + 1];
    MagicTrail* right = &g_MagicTrails[effect->trail + 2];
    SVECTOR* middlePoints = g_MagicTrailPoints[effect->trail];
    SVECTOR* leftPoints = g_MagicTrailPoints[effect->trail + 1];
    SVECTOR* rightPoints = g_MagicTrailPoints[effect->trail + 2];
    s32 i;
    s32 next;
    s32 step;
    s32 count;
    VECTOR direction;

    if (!g_BattlePaused) {
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_STANDING_FOOT].m, &ctx->center, &ctx->origin);
        ctx->origin.vy = 0;
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_KICKING_FOOT].m, &ctx->center, &ctx->outer);
        direction.vx = ctx->outer.vx - ctx->origin.vx;
        direction.vy = 0;
        direction.vz = ctx->outer.vz - ctx->origin.vz;
        VectorNormal(&direction, &direction);
        ctx->outer.vx += (direction.vx * 300) >> 12;
        ctx->outer.vz += (direction.vz * 300) >> 12;
        MagicPushWaterkickArc(middle, middlePoints, &ctx->outer, &ctx->origin, 0x80);
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_KICKING_FOOT].m, &ctx->center, &ctx->outer);
        ctx->outer.vy = -60;
        MagicPushWaterkickArc(left, leftPoints, &ctx->outer, &ctx->origin, 0x80);
        ctx->outer.vy = -10;
        MagicPushWaterkickArc(right, rightPoints, &ctx->outer, &ctx->origin, 0x80);
    }
    if (effect->frame == 0) {
        effect->frame++;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    // MagicDrawTrail once more, but here the loop at the end uses the same counter.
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
    if (effect->frame >= 12) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame >= effect->duration) {
            for (i = 0; i < 5; i++) {
                MagicShortenTrail(middle, left, right);
                if (middle->count == 0) {
                    effect->startFrame = EFFECT_DONE;
                    break;
                }
            }
        }
        effect->frame++;
    }
}

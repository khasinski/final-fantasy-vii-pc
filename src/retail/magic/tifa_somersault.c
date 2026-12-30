//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"

// The foot describes a circle about the body. Both edges are the same line here, so the trail, from half the radius
// outwards, is drawn twice in the same place.
void MagicDrawSomersaultTrail(void) {
    TifaDrawCtx* ctx = TIFA_CTX;
    TifaTrailEffect* effect = &CURRENT_EFFECT->trail;
    MagicTrail* middle = &g_MagicTrails[effect->trail];
    MagicTrail* left = &g_MagicTrails[effect->trail + 1];
    MagicTrail* right = &g_MagicTrails[effect->trail + 2];
    SVECTOR* middlePoints = g_MagicTrailPoints[effect->trail];
    SVECTOR* leftPoints = g_MagicTrailPoints[effect->trail + 1];
    SVECTOR* rightPoints = g_MagicTrailPoints[effect->trail + 2];
    VECTOR direction;

    if (!g_BattlePaused && effect->frame < effect->duration) {
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_BODY].m, &ctx->center, &ctx->origin);
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_KICKING_FOOT].m, &ctx->center, &ctx->outer);
        direction.vx = ctx->outer.vx - ctx->origin.vx;
        direction.vy = ctx->outer.vy - ctx->origin.vy;
        direction.vz = ctx->outer.vz - ctx->origin.vz;
        VectorNormal(&direction, &direction);
        ctx->point.vx = ctx->origin.vx + ((direction.vx * 600) >> 12);
        ctx->point.vy = ctx->origin.vy + ((direction.vy * 600) >> 12);
        ctx->point.vz = ctx->origin.vz + ((direction.vz * 600) >> 12);
        MagicPushSomersaultArc(middle, middlePoints, &ctx->point, &ctx->origin, 0xC0);
        ctx->point.vx = ctx->origin.vx + ((direction.vx * 300) >> 12);
        ctx->point.vy = ctx->origin.vy + ((direction.vy * 300) >> 12);
        ctx->point.vz = ctx->origin.vz + ((direction.vz * 300) >> 12);
        MagicPushSomersaultArc(left, leftPoints, &ctx->point, &ctx->origin, 0xC0);
        ctx->point.vx = ctx->origin.vx + ((direction.vx * 300) >> 12);
        ctx->point.vy = ctx->origin.vy + ((direction.vy * 300) >> 12);
        ctx->point.vz = ctx->origin.vz + ((direction.vz * 300) >> 12);
        MagicPushSomersaultArc(right, rightPoints, &ctx->point, &ctx->origin, 0xC0);
    }
    if (effect->frame == 0) {
        effect->frame++;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    MagicDrawTrail(ctx, middle, left, right);
    if (!g_BattlePaused) {
        if (effect->frame >= effect->duration) {
            MagicShortenTrail(middle, left, right);
            if (middle->count == 0) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

// Somersault: one kick, with rays and sparks at the point of the hit.
void MagicUpdateSomersault(void) {
    SVECTOR unused; // the original reserves this space
    VECTOR direction;
    VECTOR side;
    MATRIX matrix;
    TifaDrawCtx* ctx = TIFA_CTX;
    TifaHitEffect* effect;
    TifaEffect* added;
    s32 i;
    s32 value;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->hit;
    if (effect->frame == 12) {
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &effect->pos);
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitBurstA)];
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = 0;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_KICKING_FOOT].m, &ctx->center, &ctx->point);
        if (effect->pos.vy < ctx->point.vy) {
            effect->pos.vy = ctx->point.vy;
        }
        added->hit.pos = effect->pos;
        added->hit.pos.vx += rand() % 100 - 50;
        added->hit.pos.vy += rand() % 100 - 50;
        added->hit.pos.vz += rand() % 100 - 50;
        i = 0x1400; // the size: the registers show that the original has it in the counter of the loops below
        value = rand() % 2048 + 0x1000;
        added->hit.scale = (i * value) >> 12;
        added->hit.palette = 1;
        BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattlePositionToStereoPan(&effect->pos), 0x125, 0xE7);
    }
    if (effect->frame == 12) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitSparks)];
        added->sparks.pos = effect->pos;
        added->sparks.size = 50;
        added->sparks.speed = 140;
        added->sparks.spawnFrames = 3;
        added->sparks.spawnCount = 20;
        added->sparks.duration = 8;
        added->sparks.sparkDuration = 5;
        for (i = 0; i < SPARK_COUNT; i++) {
            g_MagicSparks[i].active = 0;
        }
    }
    if (effect->frame == 12 || effect->frame == 13) {
        g_MagicBurstPos = effect->pos;
        for (i = 0; i < 8; i++) {
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitRay)];
            added->ray.duration = 3;
            added->ray.follow = 0;
            direction.vx = rand() % 4096 - 2048;
            direction.vy = rand() % 4096 - 2048;
            direction.vz = rand() % 4096 - 2048;
            VectorNormal(&direction, &direction);
            added->ray.direction.vx = direction.vx;
            added->ray.direction.vy = direction.vy;
            added->ray.direction.vz = direction.vz;
            value = rand() % 32 + 16;
            added->ray.direction.pad = value;
            added->ray.width = added->ray.widthStep = rand() % 100 + 400;
            added->ray.length = added->ray.lengthStep = rand() % 200 + 900;
            // At a right angle to the direction, and turned about it at random.
            side.vx = -direction.vy - direction.vz;
            side.vy = direction.vx - direction.vz;
            side.vz = direction.vx + direction.vy;
            VectorNormal(&side, &side);
            value = rand() % 4096;
            MagicRotateAboutAxis(value, &matrix, &direction);
            ApplyMatrixLV(&matrix, &side, &side);
            added->ray.side.vx = side.vx;
            added->ray.side.vy = side.vy;
            added->ray.side.vz = side.vz;
        }
    }
    if (effect->frame == 14) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        added->hit.pos = effect->pos;
        added->hit.scale = 0x1000;
    }
    if (effect->frame == 11) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSomersaultTrail)];
        added->trail.duration = 6;
        added->trail.trail = g_MagicNextTrail;
        MagicNewTrail(10);
        MagicNewTrail(10);
        MagicNewTrail(10);
    }
    if (effect->frame == 14) {
        BattleSpawnFootDust(g_MagicCaster);
    }
    if (effect->frame == 13) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= 28) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

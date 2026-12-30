//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"

// Final Heaven has the same trail a little further from the fist.
#ifdef TIFA_FINAL_HEAVEN
#define MagicDrawSweepTrail MagicDrawFinalHeavenTrail
#define SWEEP_DEPTH -130
#else
#define SWEEP_DEPTH -80
#endif

void MagicDrawSweepTrail(void) {
    TifaDrawCtx* ctx = TIFA_CTX;
    TifaTrailEffect* effect = &CURRENT_EFFECT->trail;
    MagicTrail* middle = &g_MagicTrails[effect->trail];
    MagicTrail* left = &g_MagicTrails[effect->trail + 1];
    MagicTrail* right = &g_MagicTrails[effect->trail + 2];
    SVECTOR* middlePoints = g_MagicTrailPoints[effect->trail];
    SVECTOR* leftPoints = g_MagicTrailPoints[effect->trail + 1];
    SVECTOR* rightPoints = g_MagicTrailPoints[effect->trail + 2];

    if (!g_BattlePaused && effect->frame < effect->duration) {
        ctx->center.vx = -170;
        ctx->center.vy = 0;
        ctx->center.vz = SWEEP_DEPTH;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &ctx->center,
                          &middlePoints[middle->write]);
        MagicTrailPush(middle, &middlePoints[middle->write]);
        ctx->center.vx = -110;
        ctx->center.vy = -120;
        ctx->center.vz = SWEEP_DEPTH;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &ctx->center, &leftPoints[left->write]);
        MagicTrailPush(left, &leftPoints[left->write]);
        ctx->center.vx = -110;
        ctx->center.vy = 120;
        ctx->center.vz = SWEEP_DEPTH;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &ctx->center, &rightPoints[right->write]);
        MagicTrailPush(right, &rightPoints[right->write]);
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

#ifndef TIFA_FINAL_HEAVEN
// Beat Rush: three punches. The first has a trail of its own, the other two share one.
void MagicUpdateBeatRush(void) {
    TifaDrawCtx* ctx;
    TifaHitEffect* effect;
    TifaEffect* added;
    s32 scale;
    s32 value;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->hit;
    ctx = TIFA_CTX;
    if (effect->frame == 5 || effect->frame == 9 || effect->frame == 12) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHitBurstA)];
        ctx->center.vx = 0;
        ctx->center.vy = 0;
        ctx->center.vz = -300;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &ctx->center, &added->hit.pos);
        added->hit.pos.vx += rand() % 100 - 50;
        added->hit.pos.vy += rand() % 100 - 50;
        added->hit.pos.vz += rand() % 100 - 50;
        scale = 0x1400;
        if (effect->frame == 12) {
            value = rand() % 1536 + 0x1000;
        } else {
            value = rand() % 2048 + 0xA00;
        }
        added->hit.scale = (scale * value) >> 12;
        added->hit.palette = 2;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&added->hit.pos), 0x15B);
    }
    if (effect->frame == 1) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSweepTrail)];
        added->trail.duration = 4;
        added->trail.trail = g_MagicNextTrail;
        MagicNewTrail(5);
        MagicNewTrail(5);
        MagicNewTrail(5);
    }
    if (effect->frame == 7) {
        added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSweepTrail)];
        added->trail.duration = 6;
        added->trail.trail = g_MagicNextTrail;
        MagicNewTrail(7);
        MagicNewTrail(7);
        MagicNewTrail(7);
    }
    if (effect->frame == 5 || effect->frame == 12) {
        BattleSpawnFootDust(g_MagicCaster);
        if (effect->frame == 12) {
            BattleQueueTargetImpact(effect->target);
        }
    }
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
#endif

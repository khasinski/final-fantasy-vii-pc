//! PSYQ=3.3 CC1=2.6.3
#include "fullcare.h"

typedef struct {
    s16 startFrame; // EFFECT_DONE frees the record
    s16 frame;
    SVECTOR pos;
    SVECTOR angles; // of a rising spark, vy: its speed
    s16 size;
    s16 radius;
    s16 speed;
    s16 pad1A;
} MagicParticle;

typedef void (*MagicParticleTask)(MagicParticle* spark);

#define PARTICLE_COUNT 200
#define SPARKS_PER_FRAME 3
#define SPARKS_FRAMES 20

#define RINGS_FRAMES 30
#define RING_FRAMES 15
#define RING_INTERVAL 5

#define RISE_FRAMES 10
#define RISE_FADE_FRAMES 5

#define CIRCLE_FRAMES 25
#define CIRCLE_FADE_FRAMES 5 // to come and to go
#define CIRCLE_HEIGHT 3000

// The pillar comes, then narrows to nothing. It fades in the second half of that time.
#define PILLAR_APPEAR_FRAMES 10
#define PILLAR_FRAMES 40
#define PILLAR_FADE_FRAME 20

// Frames of the effect on one target
#define RINGS_FRAME 5
#define RISE_FRAME 10
#define CIRCLE_FRAME 15
#define PILLAR_FRAME 25
#define HIT_FRAME 35
#define END_FRAME 75
#define DARK_FRAMES 5

MagicParticle g_MagicParticles[PARTICLE_COUNT];
MagicParticleTask g_MagicParticleTasks[PARTICLE_COUNT]; // NULL: the record is free

#include "particle_pool.c"

void MagicDrawRing(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    s32 level;

    if (effect->frame < RING_FRAMES) {
        level = (effect->frame << 12) / RING_FRAMES;
        g_MagicRingMatrix.m[0][0] = g_MagicRingMatrix.m[1][2] = g_MagicRingMatrix.m[2][1] =
            ((level * 0x780) >> 12) + 0x80;
        g_MagicRing.color = level;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicRingMatrix.t[0] = effect->pos.vx;
    g_MagicRingMatrix.t[1] = 0;
    g_MagicRingMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicRingMatrix, g_MagicRingWork);
    SetRotMatrix(g_MagicRingWork);
    SetTransMatrix(g_MagicRingWork);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicOpenRings(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    EffectPosSlot* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % RING_INTERVAL == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos = effect->pos;
    }
    if (++effect->frame >= RINGS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateRisingSpark(MagicParticle* spark) {
    s32 frame = spark->frame;
    s32 level;

    if (frame < RISE_FRAMES) {
        g_MagicRisingSpark.r = g_MagicRisingSpark.g = g_MagicRisingSpark.b = 0x80;
    } else if ((frame -= RISE_FRAMES) < RISE_FADE_FRAMES) {
        level = (frame << 12) / RISE_FADE_FRAMES;
        g_MagicRisingSpark.r = g_MagicRisingSpark.g = g_MagicRisingSpark.b = (-(level << 7) >> 12) + 0x80;
    } else {
        spark->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&spark->pos, spark->size, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicRisingSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        spark->frame++;
        spark->pos.vy += spark->angles.vy;
        spark->angles.vy = (spark->angles.vy * 31) >> 5;
    }
}

void MagicRaiseSparks(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    MagicParticle* spark;
    s32 radius;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < SPARKS_PER_FRAME; i++) {
        spark = MagicAddParticle(MagicUpdateRisingSpark);
        radius = rand() % 1000;
        angle = rand() & 0xFFF;
        spark->pos.vx = effect->pos.vx + ((radius * rsin(angle)) >> 12);
        spark->pos.vy = 0;
        spark->pos.vz = effect->pos.vz + ((radius * rcos(angle)) >> 12);
        spark->angles.vy = -(rand() % 200 + 200);
        spark->size = rand() % 0x400 + 0x400;
    }
    if (++effect->frame >= SPARKS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateCirclingSpark(MagicParticle* spark) {
    s32 frame = spark->frame;
    s32 level;

    if (frame < CIRCLE_FADE_FRAMES) {
        level = (frame << 12) / CIRCLE_FADE_FRAMES;
        g_MagicCirclingSpark.r = g_MagicCirclingSpark.g = g_MagicCirclingSpark.b = level >> 5;
    } else if ((frame -= CIRCLE_FADE_FRAMES) < CIRCLE_FRAMES) {
        g_MagicCirclingSpark.r = g_MagicCirclingSpark.g = g_MagicCirclingSpark.b = 0x80;
    } else if ((frame -= CIRCLE_FRAMES) < CIRCLE_FADE_FRAMES) {
        level = (frame << 12) / CIRCLE_FADE_FRAMES;
        g_MagicCirclingSpark.r = g_MagicCirclingSpark.g = g_MagicCirclingSpark.b = (-(level << 7) >> 12) + 0x80;
    } else {
        spark->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&spark->angles, &g_MagicSparkWork->matrix);
    g_MagicSparkWork->vector.vx = spark->radius;
    g_MagicSparkWork->vector.vy = g_MagicSparkWork->vector.vz = 0;
    ApplyMatrixSV(&g_MagicSparkWork->matrix, &g_MagicSparkWork->vector, &g_MagicSparkWork->vector);
    g_MagicSparkWork->vector.vx += spark->pos.vx;
    g_MagicSparkWork->vector.vy += spark->pos.vy;
    g_MagicSparkWork->vector.vz += spark->pos.vz;
    BattleSetBillboardMatrix(&g_MagicSparkWork->vector, spark->size, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicCirclingSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        spark->frame++;
        spark->pos.vy += spark->speed;
        spark->angles.vx += 0x12;
        spark->angles.vy += 0x45;
        spark->angles.vz += 0x78;
    }
}

void MagicDropSparks(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    MagicParticle* spark;
    s32 radius;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < SPARKS_PER_FRAME; i++) {
        spark = MagicAddParticle(MagicUpdateCirclingSpark);
        radius = rand() % 2500 + 500;
        angle = rand() & 0xFFF;
        spark->pos.vx = effect->pos.vx + ((radius * rsin(angle)) >> 12);
        spark->pos.vy = -CIRCLE_HEIGHT;
        spark->pos.vz = effect->pos.vz + ((radius * rcos(angle)) >> 12);
        spark->angles.vx = rand() & 0xFFF;
        spark->angles.vy = rand() & 0xFFF;
        spark->angles.vz = rand() & 0xFFF;
        spark->size = rand() % 0x400 + 0x400;
        spark->radius = rand() % 190 + 10;
        spark->speed = rand() % 50 + 35;
    }
    if (++effect->frame >= SPARKS_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawPillar(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 level;

    if (frame < PILLAR_APPEAR_FRAMES) {
        level = (frame << 12) / PILLAR_APPEAR_FRAMES;
        g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[2][2] = 0x1000;
        g_MagicPillar.color = 0x1000 - level;
    } else if ((frame -= PILLAR_APPEAR_FRAMES) < PILLAR_FRAMES) {
        level = (frame << 12) / PILLAR_FRAMES;
        g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[2][2] = (-(level << 12) >> 12) + 0x1000;
        if (frame < PILLAR_FADE_FRAME) {
            g_MagicPillar.color = 0;
        } else {
            level = ((frame - PILLAR_FADE_FRAME) << 12) / (PILLAR_FRAMES - PILLAR_FADE_FRAME);
            g_MagicPillar.color = level;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicPillarMatrix.t[0] = effect->pos.vx;
    g_MagicPillarMatrix.t[1] = 0;
    g_MagicPillarMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicPillarMatrix, g_MagicPillarWork);
    SetRotMatrix(g_MagicPillarWork);
    SetTransMatrix(g_MagicPillarWork);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        BattleEnqueueLoadImage(&g_MagicPalette, (u32*)g_MagicPalettes[effect->frame & (COLORS - 1)]);
    } else {
        BattleEnqueueLoadImage(&g_MagicPalette, (u32*)g_MagicPalettes[g_MagicPausedFrames & (COLORS - 1)]);
        g_MagicPausedFrames++;
    }
}

void MagicUpdateTarget(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    EffectPosSlot* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0x800, DARK_FRAMES);
    }
    if (effect->frame == RINGS_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicOpenRings)];
        child->pos = effect->pos;
    }
    if (effect->frame == RISE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicRaiseSparks)];
        child->pos = effect->pos;
    }
    if (effect->frame == CIRCLE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDropSparks)];
        child->pos = effect->pos;
    }
    if (effect->frame == PILLAR_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos = effect->pos;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->startFrame); // the target, see follow.c
    }
    if (effect->frame == END_FRAME) {
        BattleStartStageFade(0, DARK_FRAMES);
    }
    if (effect->frame == END_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

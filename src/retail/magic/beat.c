//! PSYQ=3.3 CC1=2.6.3
#include "beat.h"
#include "effect_prims.h"
#include "work_types.h"

// The value on the way from one to the other, after some of the frames.
#define LERP_FRAMES(from, to, frame, frames) ((from) + ((to) - (from)) * (frame) / (frames))

// Of the pillar
#define FADE_IN 15
#define SHINE 25
#define FADE_OUT 15

// Of a spark
#define SPARK_FADE_FRAMES 5
#define SPARK_FALL_FRAMES 25

#define SPARK_SPAWN_FRAMES 10
#define SPIRAL_FRAMES 20
#define GLINT_COUNT 20

// Of the whole effect
#define LIGHT_FRAME 56
#define HIT_FRAME 97

typedef struct {
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR scale;
} MagicSparkWork;

u8 g_MagicGlintFrameCount;
extern SpriteAnim g_MagicBurstA;
extern SpriteAnim g_MagicBurstB;
extern ModelRenderDesc g_MagicPillar;
extern SpriteRenderDesc g_MagicSpark;
extern MagicSparkWork* g_MagicSparkWork;
extern SpriteRenderDesc g_MagicGlint;
SpriteRenderDesc g_MagicBurst;
extern VectorWork* g_MagicGlintWork;

// A pillar of light on the target, while the stage is darker.
void MagicDrawPillar(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < FADE_IN) {
        if (frame == 0) {
            BattleStartStageFade(0x800, FADE_IN);
        }
        g_MagicPillar.color = LERP_FRAMES(0x1000, 0x800, frame, FADE_IN);
    } else if ((frame -= FADE_IN) < SHINE) {
        g_MagicPillar.color = 0x800;
    } else if ((frame -= SHINE) < FADE_OUT) {
        if (frame == 0) {
            BattleStartStageFade(0, FADE_OUT);
        }
        g_MagicPillar.color = LERP_FRAMES(0x800, 0x1000, frame, FADE_OUT);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, 0x800, effect->depth);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Falls onto the target from above, turning.
void MagicDrawSpark(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 size;

    if (frame < SPARK_FADE_FRAMES) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b =
            LERP_FRAMES(0, 0x80, frame, SPARK_FADE_FRAMES);
        size = effect->size;
    } else if ((frame -= SPARK_FADE_FRAMES) < SPARK_FALL_FRAMES - SPARK_FADE_FRAMES) {
        PRIM_WORD(g_MagicSpark.color) = FT4_GREY_TRANS;
        size = effect->size;
    } else if ((frame -= SPARK_FALL_FRAMES - SPARK_FADE_FRAMES) < SPARK_FADE_FRAMES) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b =
            LERP_FRAMES(0x80, 0, frame, SPARK_FADE_FRAMES);
        size = LERP_FRAMES(effect->size, 0, frame, SPARK_FADE_FRAMES);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicSparkWork->rotation.vx = 0;
    g_MagicSparkWork->rotation.vy = 0;
    g_MagicSparkWork->rotation.vz = effect->u.turn.roll;
    RotMatrixYXZ(&g_MagicSparkWork->rotation, &g_MagicSparkWork->matrix);
    g_MagicSparkWork->scale.vx = g_MagicSparkWork->scale.vy = g_MagicSparkWork->scale.vz = size;
    ScaleMatrix(&g_MagicSparkWork->matrix, &g_MagicSparkWork->scale);
    BattleSetMatrixPosition(&effect->pos, effect->depth, &g_MagicSparkWork->matrix);
    SetRotMatrix(&g_MagicSparkWork->matrix);
    SetTransMatrix(&g_MagicSparkWork->matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < SPARK_FALL_FRAMES) {
            effect->pos.vy += 75;
            effect->u.turn.roll += 0x80;
        }
        effect->frame++;
    }
}

void MagicSpawnSparks(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    MagicLightEffect* spark;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 1; i++) {
        spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
        spark->startFrame = SPARK_SPAWN_FRAMES - effect->frame; // never read
        BattleGetPartPosition(effect->startFrame, rand() % g_BattleModels[effect->startFrame].numBones, &spark->pos);
        spark->pos.vx += rand() % 200 - 100;
        spark->pos.vy += rand() % 200 - 1975;
        spark->pos.vz += rand() % 200 - 100;
        spark->u.turn.roll = rand() & 0xFFF;
        spark->size = rand() % 1024 + 0x400;
        spark->depth = effect->depth;
    }
    if (++effect->frame >= SPARK_SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Thrown up and outwards from the target when it is hit.
void MagicDrawGlint(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, -0x100);
    g_MagicGlint.frameIndex = effect->frame / 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame / 2 >= g_MagicGlintFrameCount) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->u.velocity.vx;
        effect->pos.vy += effect->u.velocity.vy;
        effect->pos.vz += effect->u.velocity.vz;
        effect->u.velocity.vx = effect->u.velocity.vx * 3 >> 2;
        effect->u.velocity.vy = (effect->u.velocity.vy * 7 >> 3) + 30;
        effect->u.velocity.vz = effect->u.velocity.vz * 3 >> 2;
    }
}

void MagicDrawBurst(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->size, effect->depth);
    g_MagicBurst.frames = effect->startFrame == 0 ? &g_MagicBurstA : &g_MagicBurstB;
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        // The number of frames is read as a byte, as in g_MagicGlintFrameCount.
        if (++effect->frame >= (u8)g_MagicBurst.frames->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Bursts of light spiral up around the target; depth is the radius. Nothing starts this.
void MagicUpdateSpiral(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    MagicLightEffect* burst;

    if (g_BattlePaused) {
        return;
    }
    burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
    burst->startFrame = effect->frame & 1;
    burst->pos.vx = effect->pos.vx + ((rsin(effect->u.turn.angle) * effect->depth) >> 12);
    burst->pos.vy = effect->pos.vy + rand() % 100 - 50;
    burst->pos.vz = effect->pos.vz + ((rcos(effect->u.turn.angle) * effect->depth) >> 12);
    burst->size = rand() % 4096 + 0x1000;
    burst->depth = -(burst->size * 16) >> 9;
    effect->pos.vy -= 40;
    effect->u.turn.angle += 0x280;
    if (++effect->frame >= SPIRAL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The effect on one target.
void MagicUpdateLight(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;
    MagicLightEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == LIGHT_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz;
        child->depth = effect->depth;
    }
    if (effect->frame == LIGHT_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnSparks)];
        child->startFrame = effect->startFrame;
        child->depth = effect->depth;
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < GLINT_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlint)];
            child->pos = effect->pos;
            g_MagicGlintWork->vector.vx = 0;
            g_MagicGlintWork->vector.vy = rand() & 0xFFF;
            g_MagicGlintWork->vector.vz = -(rand() % 256 + 0x200);
            RotMatrixYXZ(&g_MagicGlintWork->vector, &g_MagicGlintWork->matrix);
            g_MagicGlintWork->vector.vx = rand() % 200 + 300;
            g_MagicGlintWork->vector.vy = 0;
            g_MagicGlintWork->vector.vz = 0;
            ApplyMatrixSV(&g_MagicGlintWork->matrix, &g_MagicGlintWork->vector, &child->u.velocity);
        }
        BattleQueueTargetImpact(effect->startFrame);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnLight(s32 target, s32 caster) {
    MagicLightEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLight)];

    effect->startFrame = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->depth = -g_BattleModels[target].collisionRadius;
}

void MagicUpdateSounds(void) {
    MagicLightEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 5) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x15);
    } else if (effect->frame == LIGHT_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x11E);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

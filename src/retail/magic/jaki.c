//! PSYQ=3.3 CC1=2.6.3
#include "jaki.h"

#define PARTICLE_COUNT 150
#define SPAWN_FRAMES 15
#define HIT_FRAME 15
#define PARTICLE_FLIGHT 5 // frames

typedef struct {
    s16 startFrame; // of a spark: its picture; a streak gets one too, but is always drawn with the first
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    MATRIX* matrix; // of a streak
    s16 size;
    s16 pad1A;
} MagicParticle;

typedef void (*MagicParticleTask)(MagicParticle*);

MagicParticleTask g_MagicParticleTasks[PARTICLE_COUNT];
MagicParticle g_MagicParticles[PARTICLE_COUNT];
extern SpriteRenderDesc g_MagicSpark;
extern SpriteRenderDesc g_MagicStreak;
s32 g_MagicNextMatrix;
extern MATRIX g_MagicStreakTurn;
MATRIX g_MagicMatrices[PARTICLE_COUNT];

// Not that of the pool: it counts down.
void MagicClearParticles(void) {
    s32 i;

    for (i = PARTICLE_COUNT - 1; i >= 0; i--) {
        g_MagicParticleTasks[i] = NULL;
    }
}

#define POOL_OWN_CLEAR
#include "particle_pool.c"

void MagicDrawSpark(MagicParticle* spark) {
    s32 frame;

    frame = spark->frame;
    if (frame < 2) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = frame << 6;
    } else if ((frame -= 2) < 3) {
        g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = -(frame << 7) / 2 + 0x80;
    } else {
        spark->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&spark->pos, spark->size, 0);
    g_MagicSpark.frameIndex = spark->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    spark->frame++;
    spark->pos.vx += spark->velocity.vx;
    spark->pos.vy += spark->velocity.vy;
    spark->pos.vz += spark->velocity.vz;
}

void MagicDrawStreak(MagicParticle* streak) {
    MATRIX* matrix = SCRATCH_MATRIX;
    VECTOR* scale = SCRATCH_SCALE;
    s32 frame;

    frame = streak->frame;
    if (frame < 2) {
        g_MagicStreak.color.r = g_MagicStreak.color.g = g_MagicStreak.color.b = frame << 6;
    } else if ((frame -= 2) < 3) {
        g_MagicStreak.color.r = g_MagicStreak.color.g = g_MagicStreak.color.b = -(frame << 7) / 3 + 0x80;
    } else {
        streak->startFrame = EFFECT_DONE;
        return;
    }
    streak->matrix->t[0] = streak->pos.vx;
    streak->matrix->t[1] = streak->pos.vy;
    streak->matrix->t[2] = streak->pos.vz;
    CompMatrix(&g_BattleWorldView.m, streak->matrix, matrix);
    BattleMatrixBillboardY(matrix);
    scale->vx = scale->vy = scale->vz = streak->size;
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStreak, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    streak->frame++;
    streak->pos.vx += streak->velocity.vx;
    streak->pos.vy += streak->velocity.vy;
    streak->pos.vz += streak->velocity.vz;
}

// Puts a particle at a random place around and above the target, never below it, and lets it fly inwards.
#define PLACE_PARTICLE(particle)                                                                                       \
    vector->vx = 0;                                                                                                    \
    vector->vy = rand() & 0xFFF;                                                                                       \
    vector->vz = -(rand() & 0x7FF);                                                                                    \
    RotMatrixYXZ(vector, matrix);                                                                                      \
    vector->vx = rand() % 500 + 500;                                                                                   \
    vector->vy = 0;                                                                                                    \
    vector->vz = 0;                                                                                                    \
    ApplyMatrixSV(matrix, vector, vector);                                                                             \
    particle->pos.vx = effect->pos.vx + vector->vx * PARTICLE_FLIGHT;                                                  \
    particle->pos.vy = effect->pos.vy + vector->vy * PARTICLE_FLIGHT;                                                  \
    particle->pos.vz = effect->pos.vz + vector->vz * PARTICLE_FLIGHT;                                                  \
    particle->velocity.vx = -vector->vx;                                                                               \
    particle->velocity.vy = -vector->vy;                                                                               \
    particle->velocity.vz = -vector->vz;                                                                               \
    particle->size = rand() % 4096 + 0x1000;                                                                           \
    particle->startFrame = rand() % 3

// Sparks and streaks fly in towards the target from the sides and from above.
// Original bug: a particle keeps its place for five frames after its own, so with one or two targets, 28 in a frame,
// up to 168 would be needed, more than PARTICLE_COUNT. MagicAddParticle then returns NULL, and the original writes the
// particle to address 0.
void MagicSpawnParticles(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    SVECTOR* vector = &((VectorWork*)PSX_SCRATCHPAD(0x000))->vector; // rotation, then the way of a frame, outwards
    MATRIX* matrix = &((VectorWork*)PSX_SCRATCHPAD(0x000))->matrix;
    s32 i;

    for (i = 0; i < g_MagicSparkCount; i++) {
        particle = MagicAddParticle(MagicDrawSpark);
        if (particle == NULL) {
            break;
        }
        PLACE_PARTICLE(particle);
    }
    for (i = 0; i < g_MagicStreakCount; i++) {
        particle = MagicAddParticle(MagicDrawStreak);
        if (particle == NULL) {
            break;
        }
        PLACE_PARTICLE(particle);
        BattleMatrixFromDirection(vector, matrix);
        MulMatrix0(matrix, &g_MagicStreakTurn, &g_MagicMatrices[g_MagicNextMatrix]);
        particle->matrix = &g_MagicMatrices[g_MagicNextMatrix];
        g_MagicNextMatrix = (g_MagicNextMatrix + 1) % PARTICLE_COUNT;
    }
    if (++effect->frame >= SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateTarget(void) {
    EffectPosSlot* effect = CURRENT_EFFECT;
    EffectPosSlot* spawner;

    if (effect->frame == 0) {
        spawner = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnParticles)];
        spawner->pos = effect->pos;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->startFrame);
    }
    if (effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

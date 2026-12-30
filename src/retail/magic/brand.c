//! PSYQ=3.3 CC1=2.6.3
#include "brand.h"
#include "effect_prims.h"

// The screen flashes with each of the three bolts.
#define BOLT_FRAME 55 // of the first one, the others follow after 2 and 4 frames
#define SPARK_FRAME 65
#define RINGS_FRAME 75
#define HIT_FRAME 85

#define BOLT_HOLD_FRAMES 5
#define BOLT_FADE_FRAMES 5
#define RING_FRAMES 8
#define RING_SPAWN_FRAMES 15
#define WAVE_HOLD_FRAMES 5
#define WAVE_FADE_FRAMES 10

u8 g_MagicSparkFrameCount; // low byte of the count of g_MagicSparkA, B has as many
extern SpriteAnim g_MagicSparkB;
extern SpriteRenderDesc g_MagicBolt;
extern VECTOR g_MagicBoltScale;
extern SpriteRenderDesc g_MagicSpark;
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicWave;
MATRIX g_MagicWaveMatrix;

void MagicDrawBolt(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    s32 frame = effect->frame;

    if (frame < BOLT_HOLD_FRAMES) {
        PRIM_WORD(g_MagicBolt.color) = FT4_GREY_TRANS;
    } else if ((frame -= BOLT_HOLD_FRAMES) < BOLT_FADE_FRAMES) {
        g_MagicBolt.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
        g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = -(frame << 7) / BOLT_FADE_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->velocity, matrix);
    ScaleMatrix(matrix, &g_MagicBoltScale);
    BattleSetMatrixPosition(&effect->pos, effect->depth, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicBolt.frameIndex = effect->startFrame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBolt, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawSpark(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;

    g_MagicSpark.frames = effect->startFrame == 0 ? &g_MagicSparkA : &g_MagicSparkB;
    g_MagicSpark.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, 0x1800, effect->depth);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame >= g_MagicSparkFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawRing(void) {
    MATRIX matrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
    MagicBrandEffect* effect = CURRENT_EFFECT;

    g_MagicRing.color = effect->frame * 0x200;
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->size;
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, SCRATCH_MATRIX);
    SetRotMatrix(SCRATCH_MATRIX);
    SetTransMatrix(SCRATCH_MATRIX);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Rings one above the other from the ground up: wider to half the height, then narrower again.
void MagicSpawnRings(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;
    MagicBrandEffect* ring;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        ring = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        angle = ((effect->frame * 2 + i) << 11) / (RING_SPAWN_FRAMES * 2);
        ring->pos.vx = effect->pos.vx;
        ring->pos.vy = -(((FP12_ONE - rcos(angle)) * 500) >> 12);
        ring->pos.vz = effect->pos.vz;
        ring->size = (rsin(angle) * 0x3000) >> 16;
    }
    if (++effect->frame >= RING_SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Spreads over the ground below the rings.
void MagicDrawWave(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    s32 frame = effect->frame;

    if (frame < WAVE_HOLD_FRAMES) {
        g_MagicWave.color = 0;
    } else if ((frame -= WAVE_HOLD_FRAMES) < WAVE_FADE_FRAMES) {
        g_MagicWave.color = (frame << 12) / WAVE_FADE_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicWaveMatrix.m[0][0] = g_MagicWaveMatrix.m[1][1] = g_MagicWaveMatrix.m[2][2] =
        (effect->frame << 12) / (WAVE_HOLD_FRAMES + WAVE_FADE_FRAMES);
    g_MagicWaveMatrix.t[0] = effect->pos.vx;
    g_MagicWaveMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicWaveMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

#define SPAWN_BOLT(picture, roll)                                                                                      \
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];                                                 \
    child->startFrame = picture;                                                                                       \
    child->pos.vx = effect->pos.vx;                                                                                    \
    child->pos.vy = 0;                                                                                                 \
    child->pos.vz = effect->pos.vz;                                                                                    \
    child->velocity.vx = 0;                                                                                            \
    child->velocity.vy = 0;                                                                                            \
    child->velocity.vz = roll;                                                                                         \
    child->depth = effect->depth;                                                                                      \
    BattleScreenFlashIn(1);

void MagicUpdateBrand(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;
    MagicBrandEffect* child;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == BOLT_FRAME) {
        SPAWN_BOLT(0, -0x100);
    }
    if (effect->frame == BOLT_FRAME + 1) {
        BattleScreenFlashOut(1);
    }
    if (effect->frame == BOLT_FRAME + 2) {
        SPAWN_BOLT(0, 0x100);
    }
    if (effect->frame == BOLT_FRAME + 3) {
        BattleScreenFlashOut(1);
    }
    if (effect->frame == BOLT_FRAME + 4) {
        SPAWN_BOLT(1, 0);
    }
    if (effect->frame == BOLT_FRAME + 5) {
        BattleScreenFlashOut(1);
    }
    if (effect->frame >= SPARK_FRAME && effect->frame < SPARK_FRAME + 5) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            child->startFrame = rand() & 1;
            angle = rand() & 0xFFF;
            child->pos.vx = effect->pos.vx + ((rsin(angle) * 400) >> 12);
            child->pos.vy = -(rand() % 1000);
            child->pos.vz = effect->pos.vz + ((rcos(angle) * 400) >> 12);
            child->velocity.vy = -(rand() % 50 + 50);
            child->depth = 0;
        }
    }
    if (effect->frame == RINGS_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnRings)];
        child->pos = effect->pos;
    }
    if (effect->frame == RINGS_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
        child->pos.vx = effect->pos.vx;
        child->pos.vz = effect->pos.vz;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->startFrame);
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnBrand(s32 target, s32 caster) {
    MagicBrandEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBrand)];

    effect->startFrame = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->depth = -g_BattleModels[target].collisionRadius;
}

void MagicUpdateSounds(void) {
    MagicBrandEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == BOLT_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x13A);
    } else if (effect->frame == RINGS_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x174);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

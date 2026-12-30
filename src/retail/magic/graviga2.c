//! PSYQ=3.3 CC1=2.6.3

#include "graviga2.h"

// Demi 3: a dark sphere swallows the targets and sucks in sparks from all around. When it shrinks, the rings of sparks
// around it are thrown off and dark shock waves spread.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a ring or a shock wave: its rotation
    u8 pad[12];
} HOST_SLOT MagicGravityEffect;

#define RING_SPARKS 12
#define RING_RADIUS 1000

// Work area in the scratchpad
typedef struct {
    SVECTOR point;
    MATRIX matrix;
    MATRIX spin;
    VECTOR step;
} MagicTunnelWork;

#define TUNNEL_WORK ((MagicTunnelWork*)PSX_SCRATCHPAD(0x000))
#define RING_WORK ((VectorWork*)PSX_SCRATCHPAD(0x000))
#define SPARK_WORK ((VectorTurnWork*)PSX_SCRATCHPAD(0x000))

// Frames of the attack
#define SPHERE_FRAME 4
#define TUNNEL_FRAME 10
#define SHOCKWAVES_FRAME 54
#define HIT_FRAME 69
#define STAGE_FADE_FRAMES 4

// The tunnel fades in, stays and fades out; the sphere grows, stays and shrinks.
#define TUNNEL_IN_FRAMES 15
#define TUNNEL_FRAMES 30
#define TUNNEL_OUT_FRAMES 10
#define SPHERE_GROW_FRAMES 15
#define SPHERE_FRAMES 35
#define SPHERE_SCALE 0x3000

#define SUCK_FADE_FRAMES 5
#define SUCK_FRAMES 5
#define THROW_FRAMES 10
#define THROW_FADE_FRAMES 5
#define RING_GROW_FRAMES 5
#define RING_FRAMES 20
#define RING_COUNT 3
#define SHOCKWAVE_FRAMES 15
#define SHOCKWAVES_FRAMES 16

extern MagicGravityEffect g_BattleEffectSlots[];

void MagicDrawTunnel(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    SVECTOR* point = &TUNNEL_WORK->point;
    MATRIX* matrix = &TUNNEL_WORK->matrix;
    MATRIX* spin = &TUNNEL_WORK->spin;
    VECTOR* step = &TUNNEL_WORK->step;
    s32 frame;
    s32 i;

    frame = effect->frame;
    if (frame < TUNNEL_IN_FRAMES) {
        g_MagicTunnel.color = -(frame << 12) / TUNNEL_IN_FRAMES + 0x1000;
    } else if ((frame -= TUNNEL_IN_FRAMES) < TUNNEL_FRAMES) {
        g_MagicTunnel.color = 0;
    } else if ((frame -= TUNNEL_FRAMES) < TUNNEL_OUT_FRAMES) {
        g_MagicTunnel.color = (frame << 12) / TUNNEL_OUT_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    ApplyMatrixSV(&g_BattleWorldView.m, &effect->pos, point);
    point->vx += g_BattleWorldView.m.t[0];
    point->vy += g_BattleWorldView.m.t[1];
    point->vz += g_BattleWorldView.m.t[2];
    BattleMatrixFromDirection(point, matrix);
    step->vx = step->vy = step->vz = 0x5800;
    ScaleMatrix(matrix, step);
    g_MagicTunnelRotation.vz = effect->frame * 24;
    RotMatrixYXZ(&g_MagicTunnelRotation, spin);
    MulMatrix0(matrix, spin, matrix);
    matrix->t[0] = point->vx;
    matrix->t[1] = point->vy;
    matrix->t[2] = point->vz;
    SetRotMatrix(matrix);
    point->vx = 0;
    point->vy = 0;
    point->vz = -1000;
    ApplyRotMatrix(point, step);
    for (i = 0; i < 1; i++) {
        SetTransMatrix(matrix);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTunnel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        matrix->t[0] += step->vx;
        matrix->t[1] += step->vy;
        matrix->t[2] += step->vz;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicAddSpark(SVECTOR* pos, CVECTOR* color, s32 depth) {
    BattleSetBillboardMatrix(pos, 0x900, depth);
    g_MagicSpark.r = color->r;
    g_MagicSpark.g = color->g;
    g_MagicSpark.b = color->b;
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
}

void MagicDrawSuckedSpark(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    CVECTOR color;
    s32 frame;

    frame = effect->frame;
    if (frame < SUCK_FADE_FRAMES) {
        color.r = color.g = color.b = (frame << 7) / SUCK_FADE_FRAMES;
    } else if ((frame -= SUCK_FADE_FRAMES) < SUCK_FRAMES) {
        color.r = color.g = color.b = 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
    MagicAddSpark(&effect->pos, &color, -14);
}

void MagicDrawThrownSpark(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    CVECTOR color;
    s32 frame;

    frame = effect->frame;
    if (frame < THROW_FRAMES) {
        color.r = color.g = color.b = 0x80;
    } else if ((frame -= THROW_FRAMES) < THROW_FADE_FRAMES) {
        color.r = color.g = color.b = -(frame << 7) / THROW_FADE_FRAMES + 0x80;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
    MagicAddSpark(&effect->pos, &color, -14);
}

// Sparks circle the sphere until they are thrown off.
void MagicDrawSparkRing(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* spark;
    SVECTOR* point = &RING_WORK->vector;
    MATRIX* matrix = &RING_WORK->matrix;
    s32 frame;
    s32 radius;
    s32 speed;
    s32 i;

    frame = effect->frame;
    if (frame < RING_GROW_FRAMES) {
        radius = frame * RING_RADIUS / RING_GROW_FRAMES;
    } else if ((frame -= RING_GROW_FRAMES) < RING_FRAMES) {
        radius = RING_RADIUS;
    } else {
        RotMatrixYXZ(&effect->velocity, matrix);
        for (i = 0; i < RING_SPARKS; i++) {
            s32 angle;

            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawThrownSpark)];
            angle = (i << 12) / RING_SPARKS;
            point->vx = (rsin(angle) * RING_RADIUS) >> 12;
            point->vy = 0;
            point->vz = (rcos(angle) * RING_RADIUS) >> 12;
            ApplyMatrixSV(matrix, point, point);
            spark->pos.vx = point->vx + effect->pos.vx;
            spark->pos.vy = point->vy + effect->pos.vy;
            spark->pos.vz = point->vz + effect->pos.vz;
            speed = rand() % 0x700 + 0x500;
            spark->velocity.vx = (point->vx * speed) >> 12;
            spark->velocity.vy = (point->vy * speed) >> 12;
            spark->velocity.vz = (point->vz * speed) >> 12;
        }
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->velocity, matrix);
    for (i = 0; i < RING_SPARKS; i++) {
        s32 angle = (i << 12) / RING_SPARKS;

        point->vx = (radius * rsin(angle)) >> 12;
        point->vy = 0;
        point->vz = (radius * rcos(angle)) >> 12;
        ApplyMatrixSV(matrix, point, point);
        point->vx += effect->pos.vx;
        point->vy += effect->pos.vy;
        point->vz += effect->pos.vz;
        MagicAddSpark(point, &g_MagicSparkColor, g_MagicDepth - 14);
    }
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vx += 8;
        effect->velocity.vy += 0x80;
        effect->velocity.vz += 0x20;
    }
}

void MagicUpdateSparks(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* spark;
    SVECTOR* point = &SPARK_WORK->vector;
    SVECTOR* rotation = &SPARK_WORK->rotation;
    MATRIX* matrix = &SPARK_WORK->matrix;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    // Sparks are sucked in for 15 frames. When the last ones have arrived, the rings begin.
    if (frame < 15) {
        for (i = 0; i < 2; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuckedSpark)];
            point->vx = rand() % 3000 + 3000;
            point->vy = 0;
            point->vz = 0;
            rotation->vx = 0;
            rotation->vy = rand() & 0xFFF;
            rotation->vz = rand() % 0xA00 - 0x100;
            RotMatrixYXZ(rotation, matrix);
            ApplyMatrixSV(matrix, point, point);
            spark->pos.vx = g_MagicCenter.vx + point->vx;
            spark->pos.vy = g_MagicCenter.vy + point->vy;
            spark->pos.vz = g_MagicCenter.vz + point->vz;
            spark->velocity.vx = -point->vx / (SUCK_FADE_FRAMES + SUCK_FRAMES);
            spark->velocity.vy = -point->vy / (SUCK_FADE_FRAMES + SUCK_FRAMES);
            spark->velocity.vz = -point->vz / (SUCK_FADE_FRAMES + SUCK_FRAMES);
        }
    } else if ((frame -= 15) >= SUCK_FADE_FRAMES + SUCK_FRAMES) {
        for (i = 0; i < RING_COUNT; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkRing)];
            spark->pos = g_MagicCenter;
            spark->velocity.vx = (i << 9) / RING_COUNT;
            spark->velocity.vy = 0;
            spark->velocity.vz = (i << 11) / RING_COUNT;
        }
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// The sphere is a flat dark disc that faces the camera, under two pictures of lightning.
void MagicDrawSphere(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MATRIX* scaled = SCRATCH_MATRIX;
    MATRIX* matrix;
    s32 frame;
    s32 size;

    frame = effect->frame;
    if (frame < SPHERE_GROW_FRAMES) {
        size = frame * SPHERE_SCALE / SPHERE_GROW_FRAMES;
    } else if ((frame -= SPHERE_GROW_FRAMES) < SPHERE_FRAMES) {
        size = SPHERE_SCALE;
    } else if ((frame -= SPHERE_FRAMES) < SPHERE_GROW_FRAMES) {
        size = -(frame * SPHERE_SCALE) / SPHERE_GROW_FRAMES + SPHERE_SCALE;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicDepth = -(size * 500) >> 12;
    matrix = BattleSetBillboardMatrix(&effect->pos, (s16)size, g_MagicDepth); // the compiler needs the cast
    *scaled = *matrix;
    ScaleMatrix(scaled, &g_MagicLightningScale);
    SetRotMatrix(scaled);
    g_MagicLightning.frameIndex = effect->frame % g_MagicLightningFrames[0];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLightning, &g_CurrentDb->ot[-1], 12, g_MagicPrimBuffer);
    *scaled = *matrix;
    ScaleMatrix(scaled, &g_MagicLightningTurned);
    SetRotMatrix(scaled);
    g_MagicLightning.frameIndex = (effect->frame + 5) % g_MagicLightningFrames[0];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLightning, &g_CurrentDb->ot[-1], 12, g_MagicPrimBuffer);
    SetRotMatrix(matrix);
    g_MagicPrimBuffer = MagicAddDarkModel(&g_MagicSphere, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawShockwave(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    VECTOR* scale = SCRATCH_SCALE;
    s32 frame;

    frame = effect->frame;
    if (frame < 1) {
        g_MagicShockwave.color = 0;
    } else if ((frame -= 1) < SHOCKWAVE_FRAMES) {
        g_MagicShockwave.color = (frame << 12) / SHOCKWAVE_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    scale->vx = scale->vy = scale->vz = effect->frame * 0x600;
    RotMatrixYXZ(&effect->velocity, matrix);
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = MagicAddDarkModel(&g_MagicShockwave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicAddShockwaves(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* shockwave;

    if (g_BattlePaused) {
        return;
    }
    if (!(effect->frame & 3)) {
        shockwave = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShockwave)];
        shockwave->pos = g_MagicCenter;
        shockwave->velocity.vx = (rand() & 0x3FF) - 0x200;
        shockwave->velocity.vy = 0;
        shockwave->velocity.vz = (rand() & 0x3FF) - 0x200;
    }
    if (++effect->frame >= SHOCKWAVES_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateAttack(void) {
    MagicGravityEffect* effect = CURRENT_EFFECT;
    MagicGravityEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleStartStageFade(0x800, STAGE_FADE_FRAMES);
        g_BattleStageTint.color.b = g_BattleStageTint.color.g = g_BattleStageTint.color.r = 0x80;
    }
    if (effect->frame == SPHERE_FRAME) {
        BattleEffectRegister(MagicUpdateSparks);
    }
    if (effect->frame == SPHERE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
        child->pos = g_MagicCenter;
    }
    if (effect->frame == TUNNEL_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTunnel)];
        child->pos = g_MagicCenter;
    }
    if (effect->frame == SHOCKWAVES_FRAME) {
        BattleEffectRegister(MagicAddShockwaves);
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

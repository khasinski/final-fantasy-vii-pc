//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define PARTICLE_COUNT 300

#define RAY_FRAMES 10
#define BALL_FRAMES 16
#define SPHERE_RAY_FRAMES 20 // of a sphere: the rays that run into it start in these
#define SPHERE_BURST_FRAME 35
#define SPHERE_FRAMES 40
#define SPHERE_MAX_GROWTH 800
#define BALLS_PER_RING 16
#define SPHERE_START_FRAME 60 // of the attack, like the next two
#define HIT_FRAME 100
#define ATTACK_FRAMES 110

enum { PARTICLE_FREE, PARTICLE_RAY, PARTICLE_BALL };

typedef struct {
    s16 type;
    s16 frame;
    SVECTOR pos;
    SVECTOR motion; // the velocity of a ball, the rotation of a ray
} MagicParticle;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[6];
    s16 growth;
    s16 pad1A[3];
} HOST_SLOT MagicSphereEffect;

extern MagicSphereEffect g_BattleEffectSlots[];
MagicParticle g_MagicParticles[PARTICLE_COUNT];
s16 g_MagicTargets;
extern SpriteRenderDesc g_MagicBall;
extern ModelRenderDesc g_MagicWater;
extern s32 g_MagicWaterSphereModel[];
extern s32 g_MagicWaterDiscModel[];
SVECTOR g_MagicWaterRotation;

void MagicDrawBall(MagicParticle* ball) {
    BattleSetBillboardMatrix(&ball->pos, 0x800, 0);
    g_MagicBall.color.r = g_MagicBall.color.g = g_MagicBall.color.b = 128 - ball->frame * 8;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBall, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        ball->pos.vx += ball->motion.vx;
        ball->pos.vy += ball->motion.vy;
        ball->pos.vz += ball->motion.vz;
        if (++ball->frame == BALL_FRAMES) {
            ball->type = PARTICLE_FREE;
        }
    }
}

// A line that runs in to its centre, dark at the far end.
void MagicDrawRay(MagicParticle* ray) {
    MATRIX matrix;
    SVECTOR from;
    SVECTOR to;
    s32 flag;
    s32 p;
    LINE_G2* line;
    s32 z;

    RotMatrixYXZ(&ray->motion, &matrix);
    matrix.t[0] = ray->pos.vx;
    matrix.t[1] = ray->pos.vy;
    matrix.t[2] = ray->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    from.vz = (RAY_FRAMES - ray->frame) * 600;
    from.vx = from.vy = 0;
    RotTransSV(&from, &from, &flag);
    to.vz = (RAY_FRAMES - ray->frame) * 200;
    to.vx = to.vy = 0;
    RotTransSV(&to, &to, &flag);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    line = g_MagicPrimBuffer;
    SetLineG2(line);
    SetSemiTrans(line, 1);
    z = RotTransPers(&from, (s32*)&line->x0, &p, &flag);
    if (z > 0) {
        line->r0 = line->g0 = line->b0 = 0;
        line->r1 = 0;
        line->g1 = line->b1 = 128;
        RotTransPers(&to, (s32*)&line->x1, &p, &flag);
        AddPrim(&g_CurrentDb->ot[z >> 2], line);
        g_MagicPrimBuffer = line + 1;
    }
    if (!g_BattlePaused) {
        if (++ray->frame == RAY_FRAMES) {
            ray->type = PARTICLE_FREE;
        }
    }
}

void MagicDrawParticles(void) {
    MagicParticle* particle;
    s16 i;

    for (i = 0, particle = g_MagicParticles; i < PARTICLE_COUNT; i++, particle++) {
        switch (particle->type) {
        case PARTICLE_RAY:
            MagicDrawRay(particle);
            break;
        case PARTICLE_BALL:
            MagicDrawBall(particle);
            break;
        }
    }
}

MagicParticle* MagicAddParticle(s16 type) {
    s16 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticles[i].type == PARTICLE_FREE) {
            g_MagicParticles[i].type = type;
            g_MagicParticles[i].frame = 0;
            return &g_MagicParticles[i];
        }
    }
    return NULL;
}

// Before each of the two models. The sphere stands on the ground, the disc lies on it.
#define SET_WATER_MATRIX()                                                                                             \
    RotMatrix(&g_MagicWaterRotation, &matrix);                                                                         \
    scale.vx = scale.vy = scale.vz = effect->growth * effect->frame;                                                   \
    ScaleMatrix(&matrix, &scale);                                                                                      \
    matrix.t[0] = effect->pos.vx;                                                                                      \
    matrix.t[1] = 0;                                                                                                   \
    matrix.t[2] = effect->pos.vz;                                                                                      \
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);                                                                  \
    SetRotMatrix(&view);                                                                                               \
    SetTransMatrix(&view)

// A sphere of water on a disc of water grows around the target and fades. Rays run into it, then two rings of balls
// fly off.
void MagicDrawWaterSphere(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR spread;
    SVECTOR rotation;
    s32 flag;
    MagicSphereEffect* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    s16 i;
    s16 j;

    SET_WATER_MATRIX();
    SetFarColor(0, 0, 0);
    g_MagicWater.color = effect->frame * 100;
    g_MagicWater.model = g_MagicWaterSphereModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWater, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    SET_WATER_MATRIX();
    g_MagicWater.model = g_MagicWaterDiscModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWater, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < SPHERE_RAY_FRAMES) {
            for (i = 0; i < (SPHERE_RAY_FRAMES - effect->frame) / 4 + 1; i++) {
                // Original bug: no test for NULL, though the rays about seven or more units are too many
                particle = MagicAddParticle(PARTICLE_RAY);
                particle->pos.vx = effect->pos.vx;
                particle->pos.vy = effect->pos.vy;
                particle->pos.vz = effect->pos.vz;
                particle->motion.vx = rand() % 4096;
                particle->motion.vy = rand() % 4096;
                particle->motion.vz = 0;
            }
        }
        if (effect->frame == SPHERE_BURST_FRAME) {
            for (i = 0; i < 2; i++) {
                for (j = 0; j < BALLS_PER_RING; j++) {
                    particle = MagicAddParticle(PARTICLE_BALL);
                    if (particle != NULL) {
                        particle->pos.vx = effect->pos.vx;
                        particle->pos.vy = effect->pos.vy;
                        particle->pos.vz = effect->pos.vz;
                        spread.vx = (rsin(j * (0x1000 / BALLS_PER_RING)) * 200) >> 12;
                        spread.vy = 0;
                        spread.vz = (rcos(j * (0x1000 / BALLS_PER_RING)) * 200) >> 12;
                        rotation.vx = rotation.vy = 0;
                        rotation.vz = i * 1024 - 512;
                        RotMatrixZYX(&rotation, &matrix);
                        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                        SetRotMatrix(&matrix);
                        SetTransMatrix(&matrix);
                        RotTransSV(&spread, &particle->motion, &flag);
                    }
                }
            }
        }
        if (++effect->frame == SPHERE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateWaterSpheres(void) {
    MagicSphereEffect* effect = CURRENT_EFFECT;
    MagicSphereEffect* sphere;
    SVECTOR unused[6]; // the original reserves this space
    s16 i;

    MagicDrawParticles();
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == SPHERE_START_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                sphere = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWaterSphere)];
                BattleGetPartPosition(i, FIRST_BONE(i), &sphere->pos);
                sphere->growth = g_BattleModels[i].collisionRadius / 2;
                if (sphere->growth > SPHERE_MAX_GROWTH) {
                    sphere->growth = SPHERE_MAX_GROWTH;
                }
            }
        }
        BattlePlaySoundAtActor(0x130, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
        BattlePlaySoundAtActor(0x6C, -1, AKAO_PAN_CENTER);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicUpdateWaterSpheres);
    for (i = 0; i < PARTICLE_COUNT; i++) {
        g_MagicParticles[i].type = PARTICLE_FREE;
    }
}

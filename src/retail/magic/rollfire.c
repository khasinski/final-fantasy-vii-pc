//! PSYQ=3.3 CC1=2.6.3
#include "rollfire.h"

#define PARTICLE_COUNT 200
#define NOZZLE_BONE 2 // in bones

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR reach; // how far it flies
    s16 height;    // added to y, so positive is down
    s16 speed;     // of the height, at first downwards
    s16 lift;      // added to the speed; negative, upwards
    s16 turn;      // of the flight, in twenty frames: at a quarter of a circle it is at its farthest
    s16 pad1C;
    s16 lifetime;
} MagicFlameParticle;

typedef struct {
    SVECTOR pos;
    SVECTOR direction;
    VECTOR result;
    MATRIX matrix;
    s32 flag;
} MagicRollScratch;

extern EffectSlot g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicFlame;
extern SVECTOR* g_MagicFlamePos;
extern SVECTOR g_MagicNozzles[4];
extern MagicRollScratch* g_MagicScratch;
MagicFlameParticle g_MagicParticles[PARTICLE_COUNT];

void MagicDrawParticle(MagicFlameParticle* particle) {
    s32 way = rsin(particle->turn * particle->frame / 20);

    g_MagicFlamePos->vy = particle->pos.vy + ((particle->reach.vy * way) >> 12) + particle->height;
    if (g_MagicFlamePos->vy > 0) {
        g_MagicFlamePos->vy = -rand() % 100;
    }
    g_MagicFlamePos->vx = particle->pos.vx + ((particle->reach.vx * way) >> 12);
    g_MagicFlamePos->vz = particle->pos.vz + ((particle->reach.vz * way) >> 12);
    g_MagicFlame.frameIndex = particle->frame * 10 / particle->lifetime;
    BattleSetBillboardMatrix(g_MagicFlamePos, 0x1800, -0x180);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++particle->frame >= particle->lifetime) {
            particle->startFrame = EFFECT_DONE;
        } else {
            particle->height += particle->speed;
            particle->speed += particle->lift;
        }
    }
}

void MagicDrawParticles(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 count = 0;
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticles[i].startFrame != EFFECT_DONE) {
            MagicDrawParticle(&g_MagicParticles[i]);
            count++;
        }
    }
    if (count == 0 && g_BattleEffectCount < 3) { // only this task and MagicFlipPage are left
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicClearParticles(void) {
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        g_MagicParticles[i].startFrame = EFFECT_DONE;
    }
}

// Gives NULL when all are in use. MagicSpawnFlames does not check that: there are never more than 192.
MagicFlameParticle* MagicAddParticle(void) {
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticles[i].startFrame == EFFECT_DONE) {
            g_MagicParticles[i].startFrame = 0;
            g_MagicParticles[i].frame = 0;
            return &g_MagicParticles[i];
        }
    }
    return NULL;
}

// The reach of the flames goes up and down over six frames.
void MagicSpawnFlames(SVECTOR* pos, SVECTOR* direction, s32 frame, s32 count) {
    MagicFlameParticle* particle;
    s32 scale; // of the direction, 0x1000 is 1
    s32 i;

    for (i = 0; i < count; i++) {
        particle = MagicAddParticle();
        particle->lifetime = rand() % 15 + 10;
        particle->pos.vx = pos->vx + (rand() % 100 - 50);
        particle->pos.vy = pos->vy + (rand() % 100 - 50);
        particle->pos.vz = pos->vz + (rand() % 100 - 50);
        scale = ((rsin((frame << 12) / 6) << 10) >> 12) + 0xE00 + rand() % 0x400;
        particle->reach.vx = (direction->vx * scale) >> 12;
        particle->reach.vy = (direction->vy * scale) >> 12;
        particle->reach.vz = (direction->vz * scale) >> 12;
        particle->height = 0;
        particle->speed = 75;
        particle->lift = -(rand() % 5 + 5);
        particle->turn = rand() % 128 + 0x400;
    }
}

void MagicUpdateRoll(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        MagicClearParticles();
        BattleEffectRegister(MagicDrawParticles);
    }
    if (effect->frame == 0) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_AMB_FIRE);
    }
    if (effect->frame >= 0 && effect->frame < 58) {
        BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[g_MagicCaster].bones[NOZZLE_BONE].m,
                                    &g_MagicScratch->matrix);
        SetRotMatrix(&g_MagicScratch->matrix);
        SetTransMatrix(&g_MagicScratch->matrix);
        for (i = 0; i < 4; i++) {
            RotTrans(&g_MagicNozzles[i], &g_MagicScratch->result, &g_MagicScratch->flag);
            g_MagicScratch->pos.vx = g_MagicScratch->result.vx;
            g_MagicScratch->pos.vy = g_MagicScratch->result.vy;
            g_MagicScratch->pos.vz = g_MagicScratch->result.vz;
            g_MagicScratch->direction.vx = g_MagicNozzles[i].vx << 3;
            g_MagicScratch->direction.vy = g_MagicNozzles[i].vy << 3;
            g_MagicScratch->direction.vz = 2400;
            ApplyRotMatrix(&g_MagicScratch->direction, &g_MagicScratch->result);
            g_MagicScratch->direction.vx = g_MagicScratch->result.vx;
            g_MagicScratch->direction.vy = g_MagicScratch->result.vy;
            g_MagicScratch->direction.vz = g_MagicScratch->result.vz;
            MagicSpawnFlames(&g_MagicScratch->pos, &g_MagicScratch->direction, effect->frame, 2);
        }
    }
    if (effect->frame == 50) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame == 78) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_NULL);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

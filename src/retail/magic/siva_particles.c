//! PSYQ=3.6 CC1=2.6.3
//! JP: PSYQ=3.3 CC1=2.6.3
#include "siva.h"

#define FIELD_SIZE 20000 // how far from the middle a particle may get

MagicParticle g_MagicParticles[PARTICLE_COUNT];
MagicPuff g_MagicPuffs[PUFF_COUNT];
void (*g_MagicPuffDraws[PUFF_COUNT])(MagicPuff* puff); // NULL: the puff is free

// Moves and draws the particles; returns how many there are.
s32 MagicUpdateParticles(void) {
    s32 count = 0;
    SVECTOR* pos = (SVECTOR*)PSX_SCRATCHPAD(0x000);
    s32 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticles[i].life != 0) {
            if (!g_BattlePaused) {
                MagicApplyForces(&g_MagicParticles[i]);
            }
            pos->vx = g_MagicParticles[i].pos.vx + g_MagicParticles[i].velocity.vx;
            pos->vy = g_MagicParticles[i].pos.vy + g_MagicParticles[i].velocity.vy;
            pos->vz = g_MagicParticles[i].pos.vz + g_MagicParticles[i].velocity.vz;
            g_MagicParticles[i].draw(pos, &g_MagicParticles[i].pos, g_MagicParticles[i].life);
            if (!g_BattlePaused) {
                g_MagicParticles[i].pos = *pos;
                g_MagicParticles[i].velocity.vx -= g_MagicParticles[i].velocity.vx >> 2;
                g_MagicParticles[i].velocity.vy -= g_MagicParticles[i].velocity.vy >> 2;
                g_MagicParticles[i].velocity.vz -= g_MagicParticles[i].velocity.vz >> 2;
                g_MagicParticles[i].life--;
                if (g_MagicParticles[i].pos.vx < -FIELD_SIZE || g_MagicParticles[i].pos.vx > FIELD_SIZE ||
                    g_MagicParticles[i].pos.vz < -FIELD_SIZE || g_MagicParticles[i].pos.vz > FIELD_SIZE ||
                    g_MagicParticles[i].pos.vy > 0) {
                    g_MagicParticles[i].life = 0;
                }
            }
            count++;
        }
    }
    return count;
}

void MagicClearParticles(void) {
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        g_MagicParticles[i].life = 0;
    }
}

MagicParticle* MagicAddParticle(SVECTOR* pos, SVECTOR* velocity, s32 life) {
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticles[i].life == 0) {
            g_MagicParticles[i].pos = *pos;
            g_MagicParticles[i].velocity = *velocity;
            g_MagicParticles[i].forces = -1;
            g_MagicParticles[i].life = life;
            return &g_MagicParticles[i];
        }
    }
    return NULL;
}

// Not called: the lists of forces are complete in the data.
MagicForce* MagicAddForce(s32 kind) {
    s32 i;

    for (i = 0; i < FORCE_COUNT; i++) {
        if (g_MagicForces[i].kind == FORCE_FREE) {
            g_MagicForces[i].kind = kind;
            g_MagicForces[i].unused = 0;
            return &g_MagicForces[i];
        }
    }
    return NULL;
}

void MagicClearPuffs(void) {
    s32 i;

    for (i = 0; i < PUFF_COUNT; i++) {
        g_MagicPuffDraws[i] = NULL;
    }
}

MagicPuff* MagicAddPuff(void (*draw)(MagicPuff* puff)) {
    s32 i;

    for (i = 0; i < PUFF_COUNT; i++) {
        if (g_MagicPuffDraws[i] == NULL) {
            g_MagicPuffDraws[i] = draw;
            g_MagicPuffs[i].startFrame = 0;
            g_MagicPuffs[i].frame = 0;
            return &g_MagicPuffs[i];
        }
    }
    return NULL;
}

void MagicUpdatePuffs(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 count = 0;
    s32 i;

    for (i = 0; i < PUFF_COUNT; i++) {
        if (g_MagicPuffDraws[i] != NULL) {
            g_MagicPuffDraws[i](&g_MagicPuffs[i]);
            if (g_MagicPuffs[i].startFrame == EFFECT_DONE) {
                g_MagicPuffDraws[i] = NULL;
            } else {
                count++;
            }
        }
    }
    if (count == 0 && g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSetForces(MagicForce* forces) { g_MagicForces = forces; }

//! PSYQ=3.3 CC1=2.6.3

#include "eruption.h"

// Size of a new particle. Lava starts larger, but the later a particle comes up, the smaller it is.
#ifndef ERUPTION_SCALE
#define ERUPTION_SCALE(size, frame) ((size) * 512 + 0x800)
#endif

#define FALL_FRAMES 16

// A free particle, or NULL when all are in use.
MagicParticle* MagicAddParticle(void) {
    s16 i;

    for (i = 0; i < ERUPTION_PARTICLES; i++) {
        if (g_MagicParticles[i].active == 0) {
            g_MagicParticles[i].active = 1;
            g_MagicParticles[i].frame = 0;
            return &g_MagicParticles[i];
        }
    }
    return NULL;
}

// Draws the particles, throws up new ones for SPURT_FRAMES and lets all of them fall. They fade once they come down.
void MagicDrawEruption(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    s16 angle;
    s16 radius;
    s16 count;
    s16 vy;
    s16 i;

    for (i = 0; i < ERUPTION_PARTICLES; i++) {
        if (g_MagicParticles[i].active == 1) {
            g_MagicParticle.color.r = g_MagicParticle.color.g = g_MagicParticle.color.b =
                0x80 - g_MagicParticles[i].frame * 8;
            BattleSetBillboardMatrix(&g_MagicParticles[i].pos, g_MagicParticles[i].scale, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicParticle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame < SPURT_FRAMES) {
            for (i = 0; i < (SPURT_FRAMES - effect->frame) / 5 + 1; i++) {
                particle = MagicAddParticle();
                if (particle != NULL) {
// A bug of the original: with ERUPTION_ALL the place is made of the angle and the radius of the particle before,
// and those of the first one are not set.
#ifndef ERUPTION_ALL
                    angle = rand() % 4096;
                    radius = rand() % 200;
#endif
                    particle->pos.vx = g_MagicPathStart.vx + ((rcos(angle) * radius) >> 12);
                    particle->pos.vz = g_MagicPathStart.vz + ((rsin(angle) * radius) >> 12);
                    particle->pos.vy = g_MagicPathStart.vy;
                    angle = rand() % 4096;
#ifdef ERUPTION_ALL
                    radius = rand() % 200;
#else
                    radius = rand() % 100;
#endif
                    particle->velocity.vx = (rcos(angle) * radius) >> 12;
                    particle->velocity.vz = (rsin(angle) * radius) >> 12;
                    // The cast is needed by the compiler.
                    particle->velocity.vy = ((rsin(effect->frame << 10) * 20) >> 12) + (s16)(effect->frame * 2 - 350);
                    particle->scale = ERUPTION_SCALE(rand() % 4, effect->frame);
                }
            }
        }
        for (i = 0, count = 0, particle = g_MagicParticles; i < ERUPTION_PARTICLES; i++) {
            if (particle->active == 1) {
                particle->pos.vx += particle->velocity.vx;
                particle->pos.vy += particle->velocity.vy;
                particle->pos.vz += particle->velocity.vz;
                vy = particle->velocity.vy;
                particle->velocity.vy += 20;
                if (particle->frame == 0) {
                    if (vy < 0 && particle->velocity.vy >= 0) {
                        particle->frame = 1;
                    }
                } else if (++particle->frame == FALL_FRAMES) {
                    particle->active = 0;
                }
                count++;
            }
            particle++;
        }
        if (++effect->frame > SPURT_FRAMES && count == 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

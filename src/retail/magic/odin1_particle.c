//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

MagicParticle* g_MagicParticles;
void (*g_MagicParticleTasks[PARTICLE_COUNT])(MagicParticle* particle);

void MagicClearParticles(void) {
    s32 i;

    for (i = PARTICLE_COUNT - 1; i >= 0; i--) {
        g_MagicParticleTasks[i] = NULL;
    }
}

MagicParticle* MagicAddParticle(void (*task)(MagicParticle* particle)) {
    s32 i;
    MagicParticle* particle;

    for (i = 0, particle = g_MagicParticles; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticleTasks[i] == NULL) {
            g_MagicParticleTasks[i] = task;
            particle->startFrame = 0;
            particle->frame = 0;
            return particle;
        }
        particle++;
    }
    return NULL;
}

// Goes on until nothing else needs the particles.
void MagicUpdateParticles(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    s32 count = 0;
    s32 i;

    for (i = 0; i < PARTICLE_COUNT; i++) {
        if (g_MagicParticleTasks[i] != NULL) {
            g_MagicParticleTasks[i](&g_MagicParticles[i]);
            if (g_MagicParticles[i].startFrame == EFFECT_DONE) {
                g_MagicParticleTasks[i] = NULL;
            } else {
                count++;
            }
        }
    }
    if (count == 0 && g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
}

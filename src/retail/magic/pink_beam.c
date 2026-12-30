//! PSYQ=3.3 CC1=2.6.3
#include "spark_beam.h"

#ifndef BEAM_GROWTH
#define BEAM_GROWTH 10
#define BEAM_RANDOM_ANGLE() (rand() & 0xFFF)
#endif

// Four new sparks in each of the frames 1 to 24; ends when the last one is gone.
void MagicUpdateSparks(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicSpark* spark;
    s16 count;
    s16 i;

    MagicDrawSparks(effect);
    if (g_BattlePaused) {
        return;
    }
    effect->growth += BEAM_GROWTH;
    if (effect->frame > 0 && effect->frame < SPARK_SPAWN_FRAMES) {
        for (i = 0; i < 4; i++) {
            spark = MagicAddSpark();
            if (spark != NULL) {
                spark->radius = rand() % 800;
                spark->angle = BEAM_RANDOM_ANGLE();
            }
        }
    }
    for (i = 0, count = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].active != 0) {
            count++;
            g_MagicSparks[i].angle -= 0x80;
            if (++g_MagicSparks[i].frame == SPARK_FRAMES) {
                g_MagicSparks[i].active = 0;
            }
        }
    }
    if (++effect->frame > SPARK_SPAWN_FRAMES && count == 0) {
        effect->startFrame = EFFECT_DONE;
    }
}

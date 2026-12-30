//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"

#ifndef SNOW_SECOND_COURSE
SnowPropInit g_SnowRock = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3, 0xD0, 0x80, 0x40,
                                    SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropObstacle);
SnowPropInit g_SnowPillar = SNOW_PROP(SNOW_MODEL_ICE_ROCK, 0, 0, SNOW_DRAW_G3, 0xC0, 0x1C0, 0x1A0,
                                      SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropObstacle);
#endif

#ifdef SNOW_SECOND_COURSE
#define SNOW_OBSTACLE_AFTER_HIT SnowPropFallen
#else
#define SNOW_OBSTACLE_AFTER_HIT SnowPropObstacleFade
#endif

void SNOW_OBSTACLE_AFTER_HIT(SnowProp* prop);

// Pillars and rocks.
void SnowPropObstacle(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(2, SNOW_SFX_KNOCK_AWAY, 0);
        }
        prop->init.update = SNOW_OBSTACLE_AFTER_HIT;
    }
}

#ifndef SNOW_SECOND_COURSE
void SnowPropObstacleFade(SnowProp* prop) { SnowFadeAfterHit(prop); }
#endif

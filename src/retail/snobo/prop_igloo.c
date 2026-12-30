//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"
#include "snow.h"
#include "run_time.h"

#ifndef SNOW_SECOND_COURSE
SnowPropInit g_SnowIgloo = SNOW_PROP(SNOW_MODEL_IGLOO, 0, 0, SNOW_DRAW_G3, 0x1A0, 0xE0, 0xC0,
                                     SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropIgloo);
#endif

#ifdef SNOW_SECOND_COURSE
#define SNOW_IGLOO_VEL_X -0x1260
#define SNOW_IGLOO_VEL_Z -0x1A40
#define SNOW_IGLOO_AFTER_HIT SnowPropFallen
#else
#define SNOW_IGLOO_VEL_X -0x24C0
#define SNOW_IGLOO_VEL_Z -0x3480
#define SNOW_IGLOO_AFTER_HIT SnowPropIglooFade
#endif

void SNOW_IGLOO_AFTER_HIT(SnowProp* prop);

// An igloo breaks into three pieces and may have something inside.
void SnowPropIgloo(SnowProp* prop) {
    SnowProp* piece;

    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(3, SNOW_SFX_PROP_HIT, 0);
            prop->velocity.vx = SNOW_IGLOO_VEL_X;
            prop->velocity.vz = SNOW_IGLOO_VEL_Z;
            prop->velocity.vy = -0x24000;
            prop->init.hitRadius = 0;
            prop->init.update = SnowPropFlyApart;
            prop->init.model++;
            piece = SnowAllocProp();
            if (piece) {
                *piece = *prop;
                piece->velocity.vx = -prop->velocity.vz;
                prop->velocity.vy = -0x24800;
                piece->velocity.vz = prop->velocity.vx;
                piece->init.model = prop->init.model + 1;
                piece = SnowAllocProp();
                if (piece) {
                    *piece = *prop;
                    piece->velocity.vx = prop->velocity.vz;
                    prop->velocity.vy = -0x23800;
                    piece->velocity.vz = -prop->velocity.vx;
                    piece->init.model = prop->init.model + 2;
#ifdef SNOW_SECOND_COURSE
                    switch (prop->init.param[0]) {
                    case SNOW_IGLOO_AMBUSHER:
                        SnowSpawnAmbusher(prop);
                        break;
                    case SNOW_IGLOO_THROWN_RACER:
                        SnowSpawnThrownRacer(prop);
                        break;
                    case SNOW_IGLOO_RUNNER_LEFT:
                        SnowSpawnHiddenRacer(prop, 0);
                        break;
                    case SNOW_IGLOO_RUNNER_RIGHT:
                        SnowSpawnHiddenRacer(prop, 1);
                        break;
                    }
#else
                    if (g_SnowRunTime.digits.seconds == 7) {
                        SnowSpawnThrown(prop->section, g_SnowRider.heading + 0x800, &prop->init.pos, &prop->velocity);
                    }
#endif
                }
            }
        } else {
            prop->init.update = SNOW_IGLOO_AFTER_HIT;
        }
    }
}

void SnowPropFlyApart(SnowProp* prop) {
    if (prop->timer++ > 40) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            return;
        }
    }
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vy += prop->velocity.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->velocity.vy += SNOW_GRAVITY;
}

#ifndef SNOW_SECOND_COURSE
void SnowPropIglooFade(SnowProp* prop) { SnowFadeAfterHit(prop); }
#endif

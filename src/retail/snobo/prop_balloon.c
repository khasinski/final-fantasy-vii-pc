//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "props.h"
#include "tmd.h"

#ifndef SNOW_SECOND_COURSE
void SnowPropBalloonBob(SnowProp* prop);

SnowPropInit g_SnowBalloon =
    SNOW_PROP(SNOW_MODEL_BALLOON, 0, 0, SNOW_DRAW_FT3, 0x80, 0xC0, 0, SNOW_HITS_TOUCH_ONLY, SnowPropBalloonBob);
#endif

#ifdef SNOW_SECOND_COURSE
#define SNOW_BALLOON_TIME 60
#else
#define SNOW_BALLOON_TIME 120
#endif

u16 g_SnowBalloonPoints[6] = {1, 3, 5};

#ifdef SNOW_SECOND_COURSE
// Both take a section, which the original leaves out here. They stay in any section.
void SnowSpawnTimeAttackBanner();
void SnowSpawnSpeedUpBanner();
#endif
void SnowPropFloat(SnowProp* prop);

#ifndef SNOW_SECOND_COURSE
void SnowPropBalloonBob(SnowProp* prop) {
    if (prop->hitFlags) {
        prop->active = 0;
        SnowPlaySfx(3, SNOW_SFX_BALLOON, 0);
        g_SnowBalloonCount += g_SnowBalloonPoints[prop->init.param[0]];
    } else {
        s16 t = prop->timer++;
        prop->init.model = ((t >> 3) & 3) + SNOW_MODEL_BALLOON;
        prop->init.pos.vy += rsin(t << 5) * 2;
        if (abs(g_SnowHitSection - prop->section) < 2) {
            prop->init.update = SnowPropFloat;
        }
    }
}
#else
void SnowPropBalloonCollect(SnowProp* prop) {
    s16 phase;
    s32 diff;

    if (prop->hitFlags) {
        prop->active = 0;
        SnowPlaySfx(3, SNOW_SFX_BALLOON, 0);
        switch (prop->init.param[0]) {
        case SNOW_BALLOON_TIME_TRIAL:
            SnowSpawnTimeAttackBanner();
            g_SnowTimeTrial = 1;
            break;
        case SNOW_BALLOON_SPEED_UP:
            SnowSpawnSpeedUpBanner();
            g_SnowDoublePush = 1;
            break;
        default:
            g_SnowBalloonScore += g_SnowBalloonPoints[prop->init.param[0]];
            break;
        }
    } else {
        phase = prop->timer++;
        prop->init.model = ((phase >> 3) & 3) + SNOW_MODEL_BALLOON;
        prop->init.pos.vy += rsin(phase << 5) << 1;
        if (g_SnowHitSection) {
            diff = g_SnowHitSection - prop->section;
            if (diff < 0) {
                diff = -diff;
            }
            if (diff < 2) {
                prop->init.update = SnowPropFloat;
                g_SnowHitSection = 0;
            }
        }
    }
}
#endif

void SnowPropFloat(SnowProp* prop) {
    if (prop->bounces++ > SNOW_BALLOON_TIME) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            return;
        }
    }
    prop->init.model = ((prop->timer++ >> 3) & 3) + SNOW_MODEL_BALLOON;
    prop->init.pos.vy += prop->velocity.vy;
    prop->velocity.vy -= 2048;
}

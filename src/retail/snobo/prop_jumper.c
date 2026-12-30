//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "props.h"
#include "tmd.h"
#include <libc.h>

#ifndef SNOW_SECOND_COURSE
SnowPropInit g_SnowJumper =
    SNOW_PROP(0, 0, 0, SNOW_DRAW_G3, 0x60, 0x100, 0xC0, SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_EFFECT_FALL), NULL);
#endif

void SnowPropFlyAway(SnowProp* prop);
void SnowPropFallen(SnowProp* prop);

static inline void SnowJumperHit(SnowProp* prop) {
    g_SnowHitSection = prop->section;
    if (prop->hitFlags & SNOW_HIT_FAST) {
        prop->velocity.vx = prop->hitVx;
        prop->velocity.vy = -0x28000;
        prop->velocity.vz = prop->hitVz;
        SnowPlaySfx(3, SNOW_SFX_PROP_HIT, 0);
        prop->init.hitRadius = 0;
        prop->init.update = SnowPropFlyAway;
    } else {
        prop->init.update = SnowPropFallen;
    }
}

void SnowPropHitCheck(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowJumperHit(prop);
    }
}

void SnowPropFlyAway(SnowProp* prop) {
    if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
        prop->active = 0;
        return;
    }

    prop->init.rot.pad = 0;
    prop->section = g_SnowCurSec;
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vy += prop->velocity.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.rot.vx -= 32;
    if (prop->velocity.vy > 0) {
        prop->fade++;
    }
}

#ifndef SNOW_SECOND_COURSE
void SnowPropFallen(SnowProp* prop) { SnowFadeAfterHit(prop); }

void SnowPropJumpBob(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowJumperHit(prop);
    } else {
        if (prop->timer-- < 0) {
            prop->velocity.vy = -0x8000;
            prop->timer = (rand() & 0x1F) + 0x20;
        }
        prop->init.pos.vy += prop->velocity.vy;
        prop->velocity.vy += SNOW_GRAVITY;
        if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
            prop->init.pos.vy = SNOW_PROP_GROUND(prop);
            prop->velocity.vy = 0;
        }
    }
}
#endif

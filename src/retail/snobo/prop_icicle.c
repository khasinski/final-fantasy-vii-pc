//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"

void SnowPropIcicleDrop(SnowProp* prop) {
#ifndef SNOW_SECOND_COURSE
    if (prop->timer++ < 8) {
        prop->init.drawMode = SNOW_DRAW_G3_GLOW;
        prop->init.drawFlags = (8 - prop->timer) << 7;
    } else {
        prop->init.drawMode = SNOW_DRAW_G3;
    }
#endif

    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.pos.vy += prop->velocity.vy;
    if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
        prop->init.update = SnowPropFadeOut;
        prop->timer = SNOW_FADE_DELAY;
    }
    if (!prop->phase && prop->init.pos.vy > SNOW_PROP_GROUND(prop) - SNOW_UNITS(32)) {
        SnowPlaySfx(3, SNOW_SFX_THUD, 0);
        prop->phase = 1;
    }
    if (prop->hitFlags & SNOW_HIT_FAST) {
        SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
        prop->hitFlags = 0;
        prop->init.hitRadius = 0;
    }
}

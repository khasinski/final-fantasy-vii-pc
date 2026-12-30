//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"

void SnowPropLogHit(SnowProp* prop);

SnowPropInit g_SnowLog = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3, 0xA0, 0x40, 0,
                                   SNOW_HITS(0, 0, SNOW_STATE_CRASH, SNOW_STATE_CRASH), SnowPropLogHit);

void SnowPropLogHit(SnowProp* prop) {
    if (prop->timer) {
        if (prop->timer++ > SNOW_FADE_DELAY) {
            if (prop->fade++ > SNOW_FADE_FRAMES) {
                prop->active = 0;
            }
        }
    } else if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(2, SNOW_SFX_KNOCK_AWAY, 0);
        }
        prop->timer = 1;
    }
}

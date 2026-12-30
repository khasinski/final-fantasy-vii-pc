//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"
#include <akao.h>

void SnowPropRowTree(SnowProp* prop);

SnowPropInit g_SnowRowTree = SNOW_PROP(0, 0, 0, SNOW_DRAW_FT3, 0x40, 0x200, 0x1C0,
                                       SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropRowTree);

void SnowPropRowTreeFall(SnowProp* prop);
void SnowPropRowTreeFade(SnowProp* prop);

void SnowPropRowTree(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            prop->init.update = SnowPropRowTreeFall;
            SnowPlaySfx(1, SNOW_SFX_KNOCK_AWAY, AKAO_VOL_MAX);
        } else {
            prop->init.update = SnowPropRowTreeFade;
        }
    }
}

void SnowPropRowTreeFall(SnowProp* prop) {
    prop->init.rot.vx += rsin(prop->timer++ >> 1) >> 2;
    prop->init.rot.pad = 0;
    if (prop->init.rot.vx > 0x480) {
        prop->init.update = SnowPropRowTreeFade;
    }
}

void SnowPropRowTreeFade(SnowProp* prop) {
    if (prop->phase++ > SNOW_FADE_DELAY && prop->fade++ > SNOW_FADE_FRAMES) {
        prop->active = 0;
    }
}

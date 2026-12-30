//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"

#ifndef SNOW_SECOND_COURSE
SnowPropInit g_SnowFigure = SNOW_PROP(0, 0, 1, SNOW_DRAW_G3, 0x98, 0x200, 0x1C0,
                                      SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropFigureIdle);
#endif

// The figure of kind 2 sways. The first game knows the kind only by the model.
#ifdef SNOW_SECOND_COURSE
#define SNOW_FIGURE_KIND(prop) ((prop)->init.param[0])
#define SNOW_FIGURE_AFTER_HIT SnowPropFallen
#else
#define SNOW_FIGURE_KIND(prop) ((prop)->init.model - SNOW_MODEL_FIGURE)
#define SNOW_FIGURE_AFTER_HIT SnowPropFigureFade
#endif

void SNOW_FIGURE_AFTER_HIT(SnowProp* prop);

void SnowPropFigureIdle(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(3, SNOW_SFX_PROP_HIT, 0);
            prop->init.update = SnowPropWobble;
        } else {
            prop->init.update = SNOW_FIGURE_AFTER_HIT;
        }
    }
    if (SNOW_FIGURE_KIND(prop) == 2) {
        SnowPropSway(prop);
    }
}

void SnowPropWobble(SnowProp* prop) {
    prop->init.rot.vx = -rsin(rsin(prop->timer << 5) >> 4) >> 3;
    prop->init.rot.pad = 0;
    if (prop->timer++ > 120) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
        }
    }
}

#ifndef SNOW_SECOND_COURSE
void SnowPropFigureFade(SnowProp* prop) {
    SnowFadeAfterHit(prop);
    if (SNOW_FIGURE_KIND(prop) == 2) {
        SnowPropSway(prop);
    }
}
#endif

void SnowPropSway(SnowProp* prop) {
    prop->init.rot.vz = rsin(rsin(prop->phase++ << 5) >> 4) >> 3;
    prop->init.rot.pad = 0;
}

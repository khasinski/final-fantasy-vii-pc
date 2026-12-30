//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"

// An icicle on the ground can still be hit for a moment, then it blinks and goes.
void SnowPropFadeOut(SnowProp* prop) {
    if (prop->timer) {
        prop->timer--;
        if (prop->hitFlags & SNOW_HIT_FAST) {
            SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
            prop->hitFlags = 0;
            prop->init.hitRadius = 0;
        }
    } else {
        prop->init.hitRadius = 0;
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
        }
    }
}

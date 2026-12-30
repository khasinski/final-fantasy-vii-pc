#ifndef RETAIL_SNOW_FALL_H
#define RETAIL_SNOW_FALL_H

#include "snow.h"

void SnowStartFall(void);

// Throws the rider down, at least at a set speed.
static inline void SnowThrowDown(void) {
    s32 speed = g_SnowRider.velocity.vy;

    g_SnowRider.state.value = SNOW_STATE_FALL;
    if (speed < 0) {
        speed = -speed;
    }
    if (speed < 0x40000) {
        speed = 0x40000;
    }
    g_SnowRider.velocity.vy = speed;
    SnowPlaySfx(2, SNOW_SFX_KNOCK_AWAY, 0);
}

// A rider who is too high above the ground starts to fall.
static inline void SnowCheckFall(s32 section) {
    if (g_SnowCurSec == section && g_SnowRider.state.bytes[0] != SNOW_STATE_FALL &&
        (g_SnowRider.ground - g_SnowRider.position.vy) >> 12 > 0x240) {
        SnowStartFall();
    }
}

#endif

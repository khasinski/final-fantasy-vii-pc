//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include <libc.h>

// The falling things wait until the rider is close.

// The first game keeps the kind of the icicle, the second one only whether it is large.
#ifdef SNOW_SECOND_COURSE
#define SNOW_ICICLE_IS_LARGE(prop) ((prop)->init.param[0])
#define SNOW_LARGE_ICICLE_RADIUS 0x180
#else
#include "sections.h"
#define SNOW_ICICLE_IS_LARGE(prop) ((prop)->init.param[0] & SNOW_ICICLE_LARGE)
#define SNOW_LARGE_ICICLE_RADIUS 0x60
#endif

// The icicle drops when the rider comes close.
void SnowPropIcicleWait(SnowProp* prop) {
    s32 dx;
    s32 dz;

    prop->fade = -(prop->section - g_SnowCurSec >= 3);
    dx = (g_SnowRider.position.vx - prop->init.pos.vx) >> 12;
    dz = (g_SnowRider.position.vz - prop->init.pos.vz) >> 12;
    if (SquareRoot0(dx * dx + dz * dz) < g_SnowRider.speed + 0x400) {
        prop->init.update = SnowPropIcicleDrop;
        if (SNOW_ICICLE_IS_LARGE(prop)) {
            prop->init.hitRadius = SNOW_LARGE_ICICLE_RADIUS;
        } else {
            prop->init.hitRadius = 0x40;
        }
        prop->init.hitAbove = 0x100;
        prop->init.highFrom = 0x100;
    }
}

#ifndef SNOW_SECOND_COURSE
void SnowPropBallWait(SnowProp* prop) {
    if (prop->section - g_SnowCurSec < 4) {
        if (--prop->timer != -1) {
            prop->fade = -1;
            return;
        }
        prop->init.hitRadius = 0xA0;
        prop->fade = 0;
        prop->velocity.vy = 0x8000;
        prop->bounces = 0;
        prop->timer = prop->init.param[3];
        prop->init.pos.vx = prop->init.param[0];
        prop->init.pos.vy = ((rand() & 0xF) << 16) + prop->init.param[1];
        prop->init.pos.vz = prop->init.param[2];
        prop->init.update = SnowPropBallBounce;
    }
}
#endif

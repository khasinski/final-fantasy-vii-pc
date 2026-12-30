//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include <game.h>
#include <akao.h>
#include "racers.h"
#include "../snobo/tmd.h"

// Where those who cross the course start to turn, and where they leave it, by X. The course goes to +Z here, so
// smaller X are on the left.
#define SNOW_COURSE_MIDDLE SNOW_WHOLE_X(-64668)
#define SNOW_COURSE_EDGE_LEFT SNOW_WHOLE_X(-66074)
#define SNOW_COURSE_EDGE_RIGHT SNOW_WHOLE_X(-63259)

// Two fields of the props have uses of their own here. The timer of a racer who crosses is the direction, 1 to the
// left, and that of one who races or slips the angle of the swing. The bounces of one who slips are how fast he turns.

inline void SnowSnowboarderCrash(SnowProp* prop);

SnowPropInit g_SnowSnowboarderAcrossInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SNOWBOARDER, SNOW_MODEL_SNOWBOARDER_2, 0, SNOW_DRAW_G3, 0, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowSnowboarderAcrossWait);
SnowPropInit g_SnowStuckSnowboarderInit =
    SNOW_PROP_TILTED(SNOW_MODEL_STUCK, 0, 0, SNOW_DRAW_G3, 0x40, 0x40, 0x40,
                     SNOW_HITS(0, 0, SNOW_STATE_CRASH, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowStuckSnowboarder);
u16 g_SnowStuckSnowboarderModels[4] = {SNOW_MODEL_STUCK, SNOW_MODEL_STUCK + 1, SNOW_MODEL_STUCK, SNOW_MODEL_STUCK + 2};
SnowPropInit g_SnowSnowboarderInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SNOWBOARDER, SNOW_MODEL_SNOWBOARDER_2, 0, SNOW_DRAW_G3, 0, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowSnowboarderWait);
SnowPropInit g_SnowSleigherAcrossInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SLEIGHER, SNOW_MODEL_SLEIGHER_2, 0, SNOW_DRAW_G3, 0, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowSleigherAcrossWait);
SnowPropInit g_SnowLostSleighInit =
    SNOW_PROP(SNOW_MODEL_LOST_SLEIGH, 0, 0, SNOW_DRAW_G3, 0, 0, 0, SNOW_HITS(0, 0, 0, 0), SnowLostSleighFall);
SnowPropInit g_SnowSleigherInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SLEIGHER, SNOW_MODEL_SLEIGHER_2, 0, SNOW_DRAW_G3, 0, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowSleigherWait);

// A racer waits hidden until the rider comes near.
static inline void SnowSpawnAcross(s16 section, SnowPropInit* init, SnowSpot* spot) {
    SnowProp* prop;

    if (!g_SnowTimeTrial) {
        SnowPlaceInit(init, section, spot);
        prop = SnowSpawnPropAs(section, init, SNOW_PROP_KEPT);
        prop->fade = -1;
        prop->timer = ((u16)spot->angle >> 11 ^ 1) & 1;
    }
}

static inline void SnowSpawnRacer(s16 section, SnowPropInit* init, SnowRacerSpot* spot) {
    SnowProp* prop;

    if (!g_SnowTimeTrial) {
        SnowPlaceInit(init, section, &spot->spot);
        prop = SnowSpawnPropAs(section, init, SNOW_PROP_KEPT);
        prop->timer = spot->phase;
        prop->init.param[0] = (spot->distance << 12) + prop->init.pos.vz;
        prop->fade = -1;
    }
}

// Starts when the rider comes near, at half the speed of the rider down the course, but at least 8 units a frame.
static inline void SnowStartAcross(SnowProp* prop, s32 sleigh) {
    s32 speed;

    if (prop->init.pos.vz - g_SnowRider.position.vz <= SNOW_UNITS(1792)) {
        speed = g_SnowRider.velocity.vz >> 1;
        if (speed < 0x8000) {
            speed = 0x8000;
        }
        prop->velocity.vz = speed;
        if (prop->timer) {
            speed = -speed;
        }
        prop->init.hitRadius = 0x40;
        prop->velocity.vx = speed;
        prop->fade = 0;
        prop->init.update = sleigh ? SnowSleigherAcross : SnowSnowboarderAcross;
    }
}

// Starts when the rider comes near, at the same speed.
static inline void SnowStartRace(SnowProp* prop, s32 sleigh) {
    s32 speed;

    if (prop->init.pos.vz - g_SnowRider.position.vz <= SNOW_UNITS(512)) {
        prop->fade = 0;
        speed = g_SnowRider.velocity.vz;
        prop->init.hitRadius = 0x40;
        prop->init.update = sleigh ? SnowSleigherRace : SnowSnowboarderRace;
        prop->velocity.vz = speed;
    }
}

static inline void SnowLeaveCourse(SnowProp* prop, s32 sleigh) {
    prop->init.update = SnowRacerLeave;
#ifndef SNOW_JAPAN
    if (!sleigh) {
        prop->init.model = SNOW_MODEL_SNOWBOARDER_THROWN;
        prop->init.subModel = SNOW_MODEL_SNOWBOARDER_THROWN_2;
    }
#endif
}

// Crosses the course and leaves it over the edge.
static inline void SnowCross(SnowProp* prop, s32 sleigh) {
    s32 x; // at first how far the rider is past the racer along Z
    s32 z;

    x = (g_SnowRider.position.vz - prop->init.pos.vz) >> 12;
    if (x > 0x200) {
        prop->active = 0;
        return;
    }
    prop->init.pos.vx += prop->velocity.vx;
    z = prop->init.pos.vz += prop->velocity.vz;
    x = (u32)prop->init.pos.vx >> 12;
    prop->init.pos.vy = SNOW_SLOPE_Y(z);
    if (prop->timer) {
        if (x < SNOW_COURSE_MIDDLE) {
            prop->init.rot.pad = 0;
            prop->velocity.vy = -0x10000;
            prop->init.rot.vy += 0x80;
            if (x < SNOW_COURSE_EDGE_LEFT) {
                SnowLeaveCourse(prop, sleigh);
            }
        }
    } else {
        if (x > SNOW_COURSE_MIDDLE) {
            prop->init.rot.pad = 0;
            prop->velocity.vy = -0x10000;
            prop->init.rot.vy -= 0x80;
            if (x > SNOW_COURSE_EDGE_RIGHT) {
                SnowLeaveCourse(prop, sleigh);
            }
        }
    }
}

// Slows down ahead of the rider and speeds up behind. While the rider is fast, the racer stays within 128 units behind
// and 4096 units ahead.
static inline s32 SnowKeepUp(SnowProp* prop) {
    s32 riderZ;
    s32 last;
    s32 speed;
    s32 z; // at first the new speed
    s32 lead;

    riderZ = g_SnowRider.position.vz;
    last = prop->velocity.vz;
    if (riderZ < prop->init.pos.vz) {
        z = last - 0x400;
    } else {
        z = last + 0x800;
    }
    if (z < 0x4000) {
        z = 0x4000;
    }
    speed = z;
    prop->velocity.vz = z;
    z = prop->init.pos.vz + prop->velocity.vz;
    lead = riderZ - z;
    if (g_SnowRider.speed > 0x200) {
        if (lead > SNOW_UNITS(128)) {
            z = riderZ - SNOW_UNITS(128);
            if (speed < g_SnowRider.velocity.vz) {
                prop->velocity.vz = g_SnowRider.velocity.vz;
            }
        } else if (lead < -SNOW_UNITS(4096)) {
            z = riderZ + SNOW_UNITS(4096);
        }
    }
    prop->init.pos.vz = z;
    prop->init.pos.vy = SNOW_SLOPE_Y(z);
    return z;
}

// Keeps close to the rider until the end of the race. A sleigh swings twice as fast, but as wide.
static inline void SnowRace(SnowProp* prop, s32 sleigh) {
    s32 z = SnowKeepUp(prop);

    if (sleigh) {
        prop->timer += 32;
        prop->init.pos.vx += rcos(prop->timer) * 32;
    } else {
        prop->timer += 16;
        prop->init.pos.vx += rcos(prop->timer) * 16;
    }
    if (prop->init.param[0] < z) {
        prop->phase = 0;
        prop->init.update = sleigh ? SnowSleigherSlip : SnowSnowboarderSlip;
    }
}

// Loses the balance: turns faster and faster and falls.
static inline void SnowSlip(SnowProp* prop, s32 sleigh) {
    s16 spin;

    prop->timer += 0x10;
    prop->init.pos.vx += rcos(prop->timer) * 8;
    prop->init.rot.pad = 0;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.pos.vy = SNOW_SLOPE_Y(prop->init.pos.vz);
    spin = prop->bounces + 8;
    prop->bounces = spin;
    prop->init.rot.vy = spin + prop->init.rot.vy;
    if (prop->phase++ > 30) {
        prop->velocity.vy = -0x20000;
        prop->init.hitRadius = 0;
        prop->init.update = sleigh ? SnowSleigherTumble : SnowSnowboarderTumble;
    }
}

void SnowSpawnSnowboarderAcross(s16 section, SnowSpot* spot) {
    SnowSpawnAcross(section, &g_SnowSnowboarderAcrossInit, spot);
}

void SnowSnowboarderAcrossWait(SnowProp* prop) { SnowStartAcross(prop, 0); }

void SnowSnowboarderAcross(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSnowboarderCrash(prop);
        return;
    }
    SnowCross(prop, 0);
}

// Knocks the racer down. A sleigh that slips is hit like a snowboarder too.
inline void SnowSnowboarderCrash(SnowProp* prop) {
    prop->init.hitRadius = 0;
    prop->velocity.vx = prop->hitVx * 3 / 4;
    prop->velocity.vy = -0x20000;
    prop->velocity.vz = prop->hitVz * 3 / 4;
    prop->init.update = SnowSnowboarderTumble;
    SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
}

// Flies through the air and gets stuck in the snow head first.
void SnowSnowboarderTumble(SnowProp* prop) {
    s32 y;
    s32 z;
    s32 ground;
    s32 ahead;

    if ((g_SnowRider.position.vz - prop->init.pos.vz) >> 12 > 0x200) {
        prop->active = 0;
        return;
    }
    prop->init.model = SNOW_MODEL_SNOWBOARDER_THROWN;
    prop->init.subModel = SNOW_MODEL_SNOWBOARDER_THROWN_2;
    prop->init.pos.vx += prop->velocity.vx;
    z = prop->init.pos.vz += prop->velocity.vz;
    prop->velocity.vy += SNOW_GRAVITY;
    y = prop->velocity.vy + prop->init.pos.vy;
    ground = SNOW_SLOPE_Y(z);
    if (prop->velocity.vy > 0 && ground - SNOW_UNITS(64) < y) {
        y = ground;
        prop->init.model = SNOW_MODEL_LOST_BOARD;
        prop->init.rot.vy = 0x200;
        prop->init.update = SnowLostBoardFall;
        prop->velocity.vy = -0x20000;
        prop->init.subModel = 0;
        prop->timer = 0;
        prop->velocity.vx >>= 1;
        prop->velocity.vz >>= 1;
        g_SnowStuckSnowboarderInit.pos.vx = prop->init.pos.vx;
        g_SnowStuckSnowboarderInit.pos.vy = y;
        g_SnowStuckSnowboarderInit.pos.vz = prop->init.pos.vz;
        SnowSpawnPropAs(SNOW_SECTION_AT(prop->init.pos.vz), &g_SnowStuckSnowboarderInit, SNOW_PROP_ACTIVE);
        ahead = prop->init.pos.vz - g_SnowRider.position.vz;
        if ((u32)((ahead >> 12) - 1) < 0xFFF) {
            SnowPlaySfx(4, SNOW_SFX_THUD, AKAO_VOL_MAX - (ahead >> 17));
        }
    }
    prop->init.pos.vy = y;
    if (prop->phase++ < 64) {
        prop->init.rot.pad = 0;
        prop->init.rot.vx -= 0x20;
    }
}

void SnowLostBoardFall(SnowProp* prop) {
    if (prop->timer++ > SNOW_FADE_DELAY && prop->fade++ > SNOW_FADE_FRAMES) {
        prop->active = 0;
        return;
    }
    prop->init.rot.pad = 0;
    prop->init.pos.vx += prop->velocity.vx;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.pos.vy = prop->velocity.vy + prop->init.pos.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.rot.vx -= 0x200;
}

// Only the legs show, kicking.
void SnowStuckSnowboarder(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        }
        prop->timer = 0;
        prop->init.update = SnowPropFallen;
    }
    prop->init.model = g_SnowStuckSnowboarderModels[(prop->timer++ >> 2) & 3];
}

void SnowRacerLeave(SnowProp* prop) {
    s32 speed;
    s32 y;
    s32 z;
    s32 ground;

    if ((g_SnowRider.position.vz - prop->init.pos.vz) >> 12 > 0x200) {
        prop->active = 0;
        return;
    }
#ifdef SNOW_JAPAN
    // The original forgets the sleighers here, who turn into snowboarders. The other releases have this in
    // SnowLeaveCourse.
    prop->init.model = SNOW_MODEL_SNOWBOARDER_THROWN;
    prop->init.subModel = SNOW_MODEL_SNOWBOARDER_THROWN_2;
#endif
    prop->init.pos.vx += prop->velocity.vx;
    z = prop->init.pos.vz += prop->velocity.vz;
    ground = SNOW_SLOPE_Y(z);
    speed = prop->velocity.vy + SNOW_GRAVITY;
    prop->velocity.vy = speed;
    y = speed + prop->init.pos.vy;
    if (speed > 0 && ground - SNOW_UNITS(64) < y) {
        prop->active = 0;
        return;
    }
    prop->init.pos.vy = y;
    prop->init.rot.pad = 0;
    prop->init.rot.vx -= 0x40;
}

void SnowSpawnSnowboarder(s16 section, SnowRacerSpot* spot) { SnowSpawnRacer(section, &g_SnowSnowboarderInit, spot); }

void SnowSnowboarderWait(SnowProp* prop) { SnowStartRace(prop, 0); }

void SnowSnowboarderRace(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSnowboarderCrash(prop);
        return;
    }
    SnowRace(prop, 0);
}

void SnowSnowboarderSlip(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSnowboarderCrash(prop);
        return;
    }
    SnowSlip(prop, 0);
}

void SnowSpawnSleigherAcross(s16 section, SnowSpot* spot) { SnowSpawnAcross(section, &g_SnowSleigherAcrossInit, spot); }

void SnowSleigherAcrossWait(SnowProp* prop) { SnowStartAcross(prop, 1); }

void SnowSleigherAcross(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSleigherCrash(prop);
        return;
    }
    SnowCross(prop, 1);
}

// The sleigh flies on alone.
void SnowSleigherCrash(SnowProp* prop) {
    SnowProp* sleigh;

    g_SnowLostSleighInit.pos.vx = prop->init.pos.vx;
    g_SnowLostSleighInit.pos.vy = prop->init.pos.vy;
    g_SnowLostSleighInit.pos.vz = prop->init.pos.vz;
    g_SnowLostSleighInit.rot.vx = prop->init.rot.vx;
    g_SnowLostSleighInit.rot.vy = prop->init.rot.vy;
    sleigh = SnowSpawnPropAs(g_SnowCurSec, &g_SnowLostSleighInit, SNOW_PROP_ACTIVE);
    sleigh->velocity.vx = prop->velocity.vx * 4 / 5;
    sleigh->velocity.vy = -0x22000;
    sleigh->velocity.vz = prop->velocity.vz * 4 / 5;
    prop->hitFlags = 0;
    prop->velocity.vx = prop->hitVx * 3 / 4;
    prop->velocity.vy = -0x20000;
    prop->velocity.vz = prop->hitVz * 3 / 4;
    prop->init.model = SNOW_MODEL_RUNNER;
    prop->init.subModel = SNOW_MODEL_LEGS_THROWN;
    prop->init.hitRadius = 0;
    prop->init.update = SnowSleigherTumble;
    SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
}

void SnowSleigherTumble(SnowProp* prop) {
    s32 speed;
    s32 y;
    s32 z;
    s32 ground;
    s32 ahead;

    if ((g_SnowRider.position.vz - prop->init.pos.vz) >> 12 > 0x200) {
        prop->active = 0;
        return;
    }
    prop->init.pos.vx += prop->velocity.vx;
    z = prop->init.pos.vz += prop->velocity.vz;
    ground = SNOW_SLOPE_Y(z);
    speed = prop->velocity.vy + SNOW_GRAVITY;
    prop->velocity.vy = speed;
    y = speed + prop->init.pos.vy;
    if (speed > 0 && ground - SNOW_UNITS(64) < y) {
        prop->active = SNOW_PROP_ACTIVE;
        prop->init.model = SNOW_MODEL_STUCK;
        prop->init.subModel = 0;
        prop->init.hitRadius = 0x40;
        prop->init.pos.vy = ground;
        prop->init.rot.vx = SNOW_SLOPE_TILT;
        prop->init.rot.vy = 0;
        prop->init.rot.pad = 0;
        prop->init.hitAbove = prop->init.highFrom = 0x40;
        prop->init.update = SnowStuckSnowboarder;
        prop->init.hitState[2] = prop->init.hitState[3] = SNOW_STATE_CRASH;
        prop->section = SNOW_SECTION_AT(prop->init.pos.vz);
        ahead = prop->init.pos.vz - g_SnowRider.position.vz;
        if ((u32)((ahead >> 12) - 1) < 0xFFF) {
            SnowPlaySfx(4, SNOW_SFX_THUD, AKAO_VOL_MAX - (ahead >> 17));
        }
    } else {
        prop->init.pos.vy = y;
        if (prop->phase++ < 64) {
            prop->init.rot.pad = 0;
            prop->init.rot.vx -= 0x20;
        }
    }
}

void SnowLostSleighFall(SnowProp* prop) {
    SnowFadeAfterHit(prop);
    prop->init.rot.pad = 0;
    prop->init.pos.vx += prop->velocity.vx;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.pos.vy = prop->velocity.vy + prop->init.pos.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.rot.vx -= 0x200;
}

void SnowSpawnSleigher(s16 section, SnowRacerSpot* spot) { SnowSpawnRacer(section, &g_SnowSleigherInit, spot); }

void SnowSleigherWait(SnowProp* prop) { SnowStartRace(prop, 1); }

void SnowSleigherRace(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSleigherCrash(prop);
        return;
    }
    SnowRace(prop, 1);
}

void SnowSleigherSlip(SnowProp* prop) {
    if (prop->hitFlags) {
        SnowSnowboarderCrash(prop);
        return;
    }
    SnowSlip(prop, 1);
}

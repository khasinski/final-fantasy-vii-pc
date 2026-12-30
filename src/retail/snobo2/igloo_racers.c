//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "racers.h"
#include "../snobo/tmd.h"
#include <libc.h>
#include <sfx.h>

// The racers who hide in igloos.
enum { AMBUSHER_MARK, AMBUSHER_TABLE, AMBUSHER_CUP };

SnowPropInit g_SnowAmbusherInit = SNOW_PROP_TILTED(
    0, 0, 0, SNOW_DRAW_G3, 0, 0, 0, SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_EFFECT_FALL), SNOW_SLOPE_TILT, NULL);
SnowPropInit g_SnowThrownRacerInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SNOWBOARDER, SNOW_MODEL_LEGS_THROWN, 0, SNOW_DRAW_G3, 0x40, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowSleigherTumble);
SnowPropInit g_SnowHiddenRacerInit =
    SNOW_PROP_TILTED(SNOW_MODEL_SNOWBOARDER, SNOW_MODEL_LEGS_THROWN, 0, SNOW_DRAW_G3, 0x40, 0x80, 0x60,
                     SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SNOW_SLOPE_TILT, SnowHiddenRacerFly);

// A racer without an igloo around him, with his mark, his table and his cup.
void SnowSpawnAmbusher(SnowProp* prop) {
    SnowProp* racer;
    SnowProp* part;

    g_SnowAmbusherInit.model = SNOW_MODEL_AMBUSHER;
    g_SnowAmbusherInit.subModel = SNOW_MODEL_AMBUSHER_2;
    g_SnowAmbusherInit.pos.vx = prop->init.pos.vx;
    g_SnowAmbusherInit.pos.vy = prop->init.pos.vy;
    g_SnowAmbusherInit.pos.vz = prop->init.pos.vz;
    g_SnowAmbusherInit.pos.pad = g_SnowAmbusherInit.pos.vy + SNOW_UNITS(1536);
    g_SnowAmbusherInit.update = SnowAmbusherAim;
    racer = SnowSpawnPropAs(prop->section, &g_SnowAmbusherInit, SNOW_PROP_ACTIVE);

    g_SnowAmbusherInit.model = 0;
    g_SnowAmbusherInit.subModel = 0;
    g_SnowAmbusherInit.update = SnowAmbusherMark;
    part = SnowSpawnPropAs(prop->section, &g_SnowAmbusherInit, SNOW_PROP_ACTIVE);
    racer->init.param[AMBUSHER_MARK] = HostWord(part);

    g_SnowAmbusherInit.model = SNOW_MODEL_TABLE;
    g_SnowAmbusherInit.subModel = 0;
    g_SnowAmbusherInit.pos.vx = prop->init.pos.vx;
    g_SnowAmbusherInit.pos.vy = prop->init.pos.vy - SNOW_UNITS(34);
    g_SnowAmbusherInit.pos.vz = prop->init.pos.vz - SNOW_UNITS(128);
    g_SnowAmbusherInit.update = NULL;
    part = SnowSpawnPropAs(prop->section, &g_SnowAmbusherInit, SNOW_PROP_ACTIVE);
    racer->init.param[AMBUSHER_TABLE] = HostWord(part);
    part->velocity.vy = -0x18000;

    g_SnowAmbusherInit.model = SNOW_MODEL_CUP;
    g_SnowAmbusherInit.subModel = 0;
    g_SnowAmbusherInit.update = NULL;
    part = SnowSpawnPropAs(prop->section, &g_SnowAmbusherInit, SNOW_PROP_ACTIVE);
    racer->init.param[AMBUSHER_CUP] = HostWord(part);
    part->velocity.vy = -0x1E000;
}

// Blinks over the racer after one second.
void SnowAmbusherMark(SnowProp* prop) {
    s32 time;

    time = prop->timer++;
    if (time > 60) {
        if (time & 4) {
            prop->init.model = SNOW_MODEL_MARK;
        } else {
            prop->init.model = 0;
        }
    }
}

// Waits two seconds, then stands up and throws the table at where the rider is.
void SnowAmbusherAim(SnowProp* prop) {
    SnowProp* part;

    if (prop->timer++ > 120) {
        prop->init.model = SNOW_MODEL_AMBUSHER_STAND;
        prop->init.subModel = SNOW_MODEL_AMBUSHER_STAND_2;
        prop->timer = 0;
        prop->init.update = SnowAmbusherStand;
        prop->init.hitRadius = 0x40;
        prop->init.hitAbove = 0x80;

        part = SNOW_PART(prop, AMBUSHER_TABLE);
        part->init.update = SnowAmbusherTable;
        part->init.hitRadius = 0xC0;
        part->init.hitAbove = 0x40;
        part->init.hitState[0] = part->init.hitState[1] = part->init.hitState[2] = part->init.hitState[3] =
            SNOW_STATE_CRASH_BACK;
        part->velocity.vx = (g_SnowRider.position.vx - part->init.pos.vx) >> 4;
        part->velocity.vz = (g_SnowRider.position.vz - part->init.pos.vz) >> 4;

        part = SNOW_PART(prop, AMBUSHER_CUP);
        part->init.update = SnowAmbusherCup;
        part->velocity.vx = (16 - (rand() & 0x1F)) << 11;
    }
}

void SnowAmbusherStand(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->velocity.vx = prop->hitVx;
            prop->velocity.vy = -0x20000;
            prop->velocity.vz = prop->hitVz;
            prop->init.model = SNOW_MODEL_RUNNER_THROWN;
            prop->init.subModel = SNOW_MODEL_LEGS_THROWN;
            prop->hitFlags = 0;
            prop->init.hitRadius = 0;
            SNOW_PART(prop, AMBUSHER_MARK)->active = 0;
            prop->init.update = SnowSleigherTumble;
            SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        } else {
            prop->timer = 0;
            prop->init.update = SnowAmbusherLeave;
        }
        return;
    }
    if (++prop->timer == 61) {
        prop->init.model = SNOW_MODEL_AMBUSHER;
        prop->init.subModel = SNOW_MODEL_AMBUSHER_2;
    }
}

void SnowAmbusherLeave(SnowProp* prop) {
    SnowProp* mark;

    if (prop->timer++ > SNOW_FADE_DELAY) {
        mark = SNOW_PART(prop, AMBUSHER_MARK);
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            mark->active = 0;
        } else {
            mark->fade = prop->fade;
        }
    }
}

void SnowAmbusherTable(SnowProp* prop) {
    s32 y;
    s32 ground;

    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz += prop->velocity.vz;
    prop->velocity.vy += SNOW_GRAVITY;
    y = prop->velocity.vy + prop->init.pos.vy;
    ground = SNOW_SLOPE_Y(prop->init.pos.vz);
    if (y > ground) {
        y = ground;
        prop->init.hitRadius = 0;
        prop->init.update = SnowPropFallen;
    }
    prop->init.pos.vy = y;
    if (prop->phase++ <= 20) {
        prop->init.rot.pad = 0;
        prop->init.rot.vx += 0x60;
    }
    if (prop->hitFlags) {
        prop->init.hitRadius = 0;
        prop->hitFlags = 0;
        SnowPlaySfx(3, SNOW_SFX_PROP_HIT, 0);
    }
}

void SnowAmbusherCup(SnowProp* prop) {
    s32 y;
    s32 ground;

    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz -= 0x4000;
    prop->velocity.vy += SNOW_GRAVITY;
    y = prop->velocity.vy + prop->init.pos.vy;
    ground = SNOW_SLOPE_Y(prop->init.pos.vz) + 32; // the original forgets SNOW_UNITS, so this is next to nothing
    if (y > ground) {
        y = ground;
        prop->init.update = SnowPropFallen;
    }
    prop->init.pos.vy = y;
}

void SnowSpawnThrownRacer(SnowProp* prop) {
    SnowProp* racer;

    g_SnowThrownRacerInit.pos = prop->init.pos;
    racer = SnowSpawnPropAs(g_SnowCurSec, &g_SnowThrownRacerInit, SNOW_PROP_ACTIVE);
    racer->velocity = prop->velocity;
}

void SnowSpawnHiddenRacer(SnowProp* prop, s32 right) {
    SnowProp* racer;

    g_SnowHiddenRacerInit.param[0] = right ? 0x20 : -0x20;
    g_SnowHiddenRacerInit.pos = prop->init.pos;
    racer = SnowSpawnPropAs(g_SnowCurSec, &g_SnowHiddenRacerInit, SNOW_PROP_ACTIVE);
    racer->velocity = prop->velocity;
}

// Flies out of the igloo and lands on his feet.
void SnowHiddenRacerFly(SnowProp* prop) {
    s32 speed;
    s32 y;
    s32 z;
    s32 ground;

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
        prop->init.model = SNOW_MODEL_AMBUSHER_STAND_2;
        prop->init.subModel = SNOW_MODEL_AMBUSHER_STAND;
        prop->init.hitRadius = 0x40;
        prop->init.hitAbove = prop->init.highFrom = 0x40;
        prop->init.hitState[2] = prop->init.hitState[3] = SNOW_STATE_CRASH;
        prop->init.pos.vy = ground;
        prop->init.rot.vx = 0;
        prop->init.rot.vy = 0;
        prop->init.rot.pad = 0;
        prop->phase = 0;
        prop->timer = 0;
        prop->init.update = SnowHiddenRacerRun;
        SnowPlaySfx(3, SFX_CLICK, 0);
        return;
    }
    prop->init.pos.vy = y;
    if (prop->phase++ < 0x40) {
        prop->init.rot.pad = 0;
        prop->init.rot.vx -= 0x40;
    }
}

// Runs in circles until he leaves the course and falls. The parameter is how far he turns in a frame.
void SnowHiddenRacerRun(SnowProp* prop, SnowDrawWork* work) {
    s32 value;
    s32 z;

    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->velocity.vx = prop->hitVx;
            prop->velocity.vy = -0x20000;
            prop->velocity.vz = prop->hitVz;
            prop->init.model = SNOW_MODEL_RUNNER_THROWN;
            prop->init.subModel = SNOW_MODEL_LEGS_THROWN;
            prop->hitFlags = 0;
            prop->init.hitRadius = 0;
            prop->init.update = SnowSleigherTumble;
            SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        } else {
            prop->timer = 0;
            prop->init.update = SnowPropFallen;
        }
        return;
    }
    if (prop->phase) {
        if (prop->init.rot.vx != 0x400) {
            prop->init.rot.vx += 0x80;
            prop->init.rot.pad = 0;
        }
        return;
    }
    if (prop->timer++ >= 15) {
        prop->init.rot.pad = 0;
        value = (s16)(prop->init.rot.vy + prop->init.param[0]);
        prop->init.rot.vy = value;
        SnowYawMatrix(value, &work->mat);
        work->vector.vx = 0;
        work->vector.vz = -0xC00;
        ApplyMatrix(&work->mat, &work->vector, (VECTOR*)work->mat.t);
        prop->init.pos.vx += work->mat.t[0] << 4;
        z = work->mat.t[2] << 4;
        z += prop->init.pos.vz;
        prop->init.pos.vz = z;
        value = prop->init.pos.vx;
        prop->init.pos.vy = SNOW_SLOPE_Y(z);
        value = (u32)value >> 12;
        if ((u32)(value - SNOW_WHOLE_X(-66144)) > 2912) {
            prop->phase = 1;
            // The original overwrites these two models right below.
            prop->init.model = SNOW_MODEL_RUNNER_LEAVES;
            prop->init.subModel = SNOW_MODEL_RUNNER_LEAVES_2;
        }
        prop->init.model = SNOW_MODEL_RUNNER;
        prop->init.subModel = SnowRunFrame(prop->timer >> 1);
    }
}

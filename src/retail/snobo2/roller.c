//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/draw.h"
#include "../snobo/tmd.h"

// A big snowball swings across the course with a runner on top of it.
enum { ROLLER_RUNNER, ROLLER_TURN_SHIFT, ROLLER_SPEED_SHIFT };

void SnowRollerThrown(SnowProp* prop);
void SnowRoller(SnowProp* prop, SnowDrawWork* work);

SnowPropInit g_SnowRollerInit = SNOW_PROP(SNOW_MODEL_ROLLER, 0, 0, SNOW_DRAW_G3, 0x60, 0xC0, 0xA0,
                                          SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowRoller);
SnowPropInit g_SnowRunnerInit =
    SNOW_PROP(SNOW_MODEL_RUNNER, SNOW_MODEL_LEGS, 0, SNOW_DRAW_G3, 0, 0, 0, SNOW_HITS(0, 0, 0, 0), NULL);
s16 g_SnowRunFrames[6] = {
    SNOW_MODEL_LEGS, SNOW_MODEL_LEGS + 1, SNOW_MODEL_LEGS + 2,
    SNOW_MODEL_LEGS, SNOW_MODEL_LEGS + 3, SNOW_MODEL_LEGS + 4,
};

void SnowSpawnRoller(s16 section, SnowRollerSpot* spot) {
    SnowProp* ball;
    SnowProp* runner;

    if (!g_SnowTimeTrial) {
        if (spot->large) {
            g_SnowRollerInit.model = SNOW_MODEL_ROLLER_LARGE;
            g_SnowRollerInit.hitRadius = 0xA0;
            g_SnowRollerInit.hitAbove = 0x100;
            g_SnowRollerInit.highFrom = 0xE0;
        } else {
            g_SnowRollerInit.model = SNOW_MODEL_ROLLER;
            g_SnowRollerInit.hitRadius = 0x60;
            g_SnowRollerInit.hitAbove = 0xC0;
            g_SnowRollerInit.highFrom = 0xA0;
        }
        SnowPlaceInit(&g_SnowRollerInit, section, &spot->spot);
        ball = SnowSpawnPropAs(section, &g_SnowRollerInit, SNOW_PROP_ACTIVE);
        ball->init.pos.vy += spot->large ? -SNOW_UNITS(128) : -SNOW_UNITS(64);
        g_SnowRunnerInit.pos.vy = ball->init.pos.vy + (spot->large ? -SNOW_UNITS(128) : -SNOW_UNITS(64));
        g_SnowRunnerInit.rot.vy = spot->spot.angle;
        runner = SnowSpawnPropAs(section, &g_SnowRunnerInit, SNOW_PROP_ACTIVE);
        ball->init.param[ROLLER_RUNNER] = HostWord(runner);
        ball->init.param[ROLLER_TURN_SHIFT] = spot->turnShift;
        ball->init.param[ROLLER_SPEED_SHIFT] = spot->speedShift;
        ball->phase = spot->phase;
    }
}

inline s16 SnowRunFrame(s32 step) { return g_SnowRunFrames[step % LEN(g_SnowRunFrames)]; }

// Turns the vector of the work area around Y. The result goes to the translation of the matrix. SnowYawMatrix stores
// the elements in another order.
static inline void SnowTurnVector(s16 angle, SnowDrawWork* work) {
    u16* entry;
    MATRIX* mat;
    s16 sin;
    s16 cos;

    mat = &work->mat;
    entry = g_SnowSinCos[angle & 0xFFF];
    sin = entry[SNOW_SIN];
    cos = entry[SNOW_COS];
    mat->m[0][1] = 0;
    mat->m[0][2] = sin;
    mat->m[1][0] = 0;
    mat->m[1][1] = 0x1000;
    mat->m[1][2] = 0;
    mat->m[2][0] = -sin;
    mat->m[2][1] = 0;
    mat->m[0][0] = cos;
    mat->m[2][2] = cos;
    ApplyMatrix(mat, &work->vector, (VECTOR*)mat->t);
}

void SnowRoller(SnowProp* prop, SnowDrawWork* work) {
    SnowProp* runner;
    s32 shift;

    runner = SNOW_PART(prop, ROLLER_RUNNER);
    if (prop->timer) {
        // The original counts the delay in the phase of the swing, so the ball now swings twice as fast. It blinks at
        // once if the phase is already past the delay.
        if (prop->phase++ > SNOW_FADE_DELAY) {
            prop->fade++;
            runner->fade++;
            if (prop->fade > SNOW_FADE_FRAMES) {
                prop->active = 0;
                runner->active = 0;
                return;
            }
        }
    } else if (prop->hitFlags) {
        g_SnowHitSection = prop->section;
        if (prop->hitFlags & SNOW_HIT_FAST) {
            // The ball goes to one side and the runner to the other.
            prop->init.hitRadius = 0;
            work->vector.vx = prop->hitVx >> 12;
            work->vector.vz = prop->hitVz >> 12;
            SnowTurnVector(0x100, work);
            prop->velocity.vx = work->mat.t[0] << 12;
            prop->velocity.vy = -0x28000;
            prop->velocity.vz = work->mat.t[2] << 12;
            prop->init.update = SnowRollerThrown;
            SnowTurnVector(-0x100, work);
            runner->velocity.vx = work->mat.t[0] << 12;
            runner->velocity.vy = -0x28000;
            runner->velocity.vz = work->mat.t[2] << 12;
            runner->init.model = SNOW_MODEL_RUNNER_THROWN;
            runner->init.update = SnowRollerThrown;
            runner->init.subModel = SNOW_MODEL_LEGS_THROWN;
            SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        } else {
            prop->timer = 1;
        }
    }

    work->vector.vx = 0;
    work->vector.vy = 0;
    shift = prop->init.param[ROLLER_TURN_SHIFT];
    work->vector.vz = rcos(prop->phase++ << shift);
    prop->init.rot.vz = rsin(prop->phase << shift);
    prop->init.rot.pad = 0;
    SnowYawMatrix(prop->init.rot.vy + 0x400, &work->mat);
    ApplyMatrixSV(&work->mat, &work->vector, &work->vector);
    shift = prop->init.param[ROLLER_SPEED_SHIFT];
    runner->init.pos.vx = prop->init.pos.vx += work->vector.vx << shift;
    runner->init.pos.vz = prop->init.pos.vz += work->vector.vz << shift;
    runner->init.subModel = SnowRunFrame(runner->phase++ >> 2);
}

void SnowRollerThrown(SnowProp* prop) {
    if (prop->timer++ > SNOW_FADE_DELAY) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            return;
        }
    }
    prop->section = g_SnowCurSec;
    prop->init.pos.vx += prop->velocity.vx;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.pos.vy = prop->velocity.vy + prop->init.pos.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.rot.pad = 0;
    prop->init.rot.vx += 0x80;
}

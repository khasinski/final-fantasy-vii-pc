//! PSYQ=3.5 CC1=2.6.3 COMM=true
#include "tmd.h"
#include "draw.h"
#include "props.h"
#include "snow.h"
#include <libgpu.h>
#include <inline_o.h>
#include <gtemac.h>

// A faster rider knocks the prop away, and tumbles instead of crashing above the second limit.
#define SNOW_FAST_HIT_SPEED 0x100
#define SNOW_TUMBLE_SPEED 0x280

// The second game rotates its props in the X, Y, Z order, and lets some of them
// stay after their section is passed.
#ifdef SNOW_SECOND_COURSE
#define SnowRotateProp RotMatrix
#define SNOW_KEEPS(prop) ((prop)->active & SNOW_PROP_KEPT)
#define SNOW_UPDATE(prop, work) (prop)->init.update(prop, work)
#else
#define SnowRotateProp RotMatrixYXZ
#define SNOW_KEEPS(prop) 0
#define SNOW_UPDATE(prop, work) (prop)->init.update(prop)
#endif

void SnowUpdateProps(SnowDrawWork* work) {
    SnowProp* prop;
    SnowTmdQueueItem* item;
    SnowTmdQueueItem* sub;
    SnowPoint* rider;
    s16* cell;
    s32 radius;
    s32 slot;
    s32 value;
    s32 delta;
    s32 i;

    work->segment = g_SnowCurSec;
    work->flag.running = g_SnowRunActive;
    rider = &work->u.rider;
    rider->x = g_SnowRider.position.vx >> 12;
    rider->y = g_SnowRider.position.vy >> 12;
    rider->z = g_SnowRider.position.vz >> 12;
    for (i = 0, prop = g_SnowProps; i < SNOW_MAX_PROPS; i++, prop++) {
        if (!prop->active) {
            continue;
        }
        if (!SNOW_KEEPS(prop) && prop->section < work->segment) {
            prop->active = 0;
            g_SnowPropSlot = i;
            continue;
        }
        if (work->flag.running && prop->init.update) {
            SNOW_UPDATE(prop, work);
            if (!prop->active) {
                continue;
            }
        }
        if (prop->fade & 1) {
            continue;
        }

        if (!prop->init.rot.pad) {
            SnowRotateProp(&prop->init.rot, &work->mat);
            delta = prop->init.scaleShift;
            if (delta) {
                cell = work->mat.m[0];
                for (value = 8; value != -1; value--) {
                    *cell++ <<= delta;
                }
            }
            prop->matrix = work->mat;
            prop->init.rot.pad = 1;
        } else {
            work->mat = prop->matrix;
        }
        work->mat.t[0] = (prop->init.pos.vx >> 12) - work->origin.x;
        work->mat.t[1] = (prop->init.pos.vy >> 12) - work->origin.y;
        work->mat.t[2] = (prop->init.pos.vz >> 12) - work->origin.z;
        gte_CompMatrix(&work->camera, &work->mat, &work->mat);

#ifdef SNOW_SECOND_COURSE
        if (prop->init.model)
#endif
        {
            item = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
            item->mat = work->mat;
            item->xformMode = SNOW_XFORM_FULL;
            item->objIdx = prop->init.model;
            item->drawMode = prop->init.drawMode;
            item->flags = prop->init.drawFlags;
            if (prop->init.subModel) {
                sub = &g_SnowTmdQueue[g_SnowTmdQueueCount++];
                sub->xformMode = SNOW_XFORM_KEEP;
                sub->objIdx = prop->init.subModel;
                sub->drawMode = prop->init.drawMode;
                sub->flags = prop->init.drawFlags;
            }
        }

        if (!prop->init.hitRadius || (!SNOW_KEEPS(prop) && prop->section != work->segment)) {
            continue;
        }
        // A rider who has just crashed is spared for the first frames.
        switch (g_SnowRider.state.bytes[0]) {
        case SNOW_STATE_CRASH:
        case SNOW_STATE_CRASH_BACK:
        case SNOW_STATE_CRASH_SPIN:
            if (g_SnowRider.stateTicks < 8) {
                continue;
            }
        }
        delta = prop->init.pos.vy >> 12;
        value = delta - prop->init.hitAbove;
        if (rider->y < value) {
            continue;
        }
        value = delta + 0x100;
        if (rider->y > value) {
            continue;
        }
        value = delta - prop->init.highFrom;
        slot = rider->y < value;
        radius = prop->init.hitRadius;
        delta = rider->x - (prop->init.pos.vx >> 12);
        value = abs(delta);
        if (value > radius) {
            continue;
        }
        delta = rider->z - (prop->init.pos.vz >> 12);
        delta = abs(delta);
        if (delta > radius || SquareRoot0(value * value + delta * delta) > radius) {
            continue;
        }

        prop->hitFlags |= SNOW_HIT_TOUCHED;
        if (prop->init.hitState[0] == SNOW_EFFECT_PASS) {
            continue;
        }
        SnowRestorePosition();
        if (g_SnowRider.speed > SNOW_FAST_HIT_SPEED) {
            prop->hitFlags |= SNOW_HIT_FAST;
            prop->hitVx = g_SnowRider.velocity.vx;
            prop->hitVz = g_SnowRider.velocity.vz;
            slot += 2;
        }
        if (prop->init.hitState[slot]) {
            value = prop->init.hitState[slot];
            if (value == SNOW_EFFECT_FALL) {
#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
                if (g_SnowRider.state.bytes[0] >= SNOW_STATE_FALL &&
                    g_SnowRider.state.bytes[0] <= SNOW_STATE_DOWN_FALL) {
#else
                if (g_SnowRider.state.bytes[0] == SNOW_STATE_FALL) {
#endif
                    value = SNOW_STATE_CRASH_BACK;
                } else {
                    value = g_SnowRider.speed > SNOW_TUMBLE_SPEED ? SNOW_STATE_TUMBLE_LEFT : SNOW_STATE_CRASH_BACK;
                }
            }
#ifdef SNOW_SECOND_COURSE
            else if (value == SNOW_EFFECT_STOP) {
                value = SNOW_STATE_CRASH_BACK;
                g_SnowRider.velocity.vx >>= 2;
                g_SnowRider.velocity.vz >>= 2;
            }
#endif
            if (value == SNOW_STATE_TUMBLE_LEFT) {
                if ((s16)(g_SnowPolyIdx % SNOW_ROW_POLYS) >= SNOW_ROW_POLYS / 2) {
                    value = SNOW_STATE_TUMBLE_RIGHT;
                }
                g_SnowRider.velocity.vx -= g_SnowRider.velocity.vx >> 1;
                g_SnowRider.velocity.vz -= g_SnowRider.velocity.vz >> 1;
            }
            g_SnowRider.state.value = value;
        } else {
            g_SnowRider.velocity.vx = g_SnowRider.velocity.vz = 0;
        }
    }
}

#ifdef SNOW_SECOND_COURSE
// What was hit stays for a while, then it blinks and goes.
void SnowPropFallen(SnowProp* prop) { SnowFadeAfterHit(prop); }
#endif

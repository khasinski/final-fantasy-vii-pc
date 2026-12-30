#ifndef RETAIL_SNOW_PROPS_H
#define RETAIL_SNOW_PROPS_H

#include "models.h"
#include "snow.h"

#define SNOW_MAX_PROPS 32

// Added to the speed of a falling prop in every frame, one world unit.
#define SNOW_GRAVITY 0x1000
// A prop that has been hit stays for a second and then blinks for half a second (at 60 frames).
#define SNOW_FADE_DELAY 60
#define SNOW_FADE_FRAMES 30
// In the first game most kinds of props have their own copy of the function that does so, called ...Fade or Fallen. In
// the second one many of them share SnowPropFallen.

// The kinds of balloons: red, blue, green, yellow and gray. The first game has no gray ones, and there a yellow one
// gives no points and does nothing else.
enum {
    SNOW_BALLOON_1_POINT,
    SNOW_BALLOON_3_POINTS,
    SNOW_BALLOON_5_POINTS,
    SNOW_BALLOON_TIME_TRIAL, // starts a time trial
    SNOW_BALLOON_SPEED_UP    // the slope pushes twice as much
};

// Every kind of balloon has its own CLUT. The upper half of the flags of a balloon makes it transparent.
#define SNOW_BALLOON_CLUT_Y 0x1F0

typedef struct {
    s32 x, y, z; // world units in 20.12, whole ones are in SnowPoint
} SnowPos;

#define SNOW_UNITS(n) ((n) * 0x1000)
#define SNOW_POS(x, y, z) SNOW_UNITS(x), SNOW_UNITS(y), SNOW_UNITS(z)

// Instead of a state of the rider in a prop.
#define SNOW_EFFECT_FALL 0x80 // the rider tumbles, or crashes at a low speed
#define SNOW_EFFECT_STOP 0x81 // the rider crashes and loses most of the speed, only in the second game
#define SNOW_EFFECT_PASS 0xFF // the rider only touches the prop

struct SnowProp;
// Takes the prop, and in the second game the work area as well.
typedef void (*SnowPropUpdate)();

// The part of a prop that is copied from its template.
typedef struct {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 subModel; // drawn in the same place, 0 for none
    /* 0x04 */ s16 scaleShift;
    /* 0x06 */ s16 pad06;
    /* 0x08 */ u32 drawMode;
    /* 0x0C */ u32 drawFlags;
    /* 0x10 */ s16 hitRadius;  // 0 for props that cannot be hit
    /* 0x12 */ s16 hitAbove;   // how high the rider can be and still hit it
    /* 0x14 */ s16 highFrom;   // the height from which the rider counts as high for hitState
    /* 0x16 */ u8 hitState[4]; // new rider state by speed and height, 0 only stops the rider
    /* 0x1A */ SVECTOR rot;    // pad is set while the matrix is up to date
    /* 0x22 */ s16 pad22;
    /* 0x24 */ VECTOR pos; // in 20.12, see SNOW_PROP_GROUND
    /* 0x34 */ SnowPropUpdate update;
    /* 0x38 */ s32 param[4];
} SnowPropInit;

// What the rider did to a prop.
#define SNOW_HIT_TOUCHED 1
#define SNOW_HIT_FAST 2 // fast enough to knock it away

typedef struct SnowProp {
    /* 0x00 */ u8 active;   // SNOW_PROP_*
    /* 0x01 */ u8 hitFlags; // SNOW_HIT_TOUCHED, SNOW_HIT_FAST
    /* 0x02 */ s16 section;
    /* 0x04 */ SnowPropInit init;
    /* 0x4C */ MATRIX matrix;
    /* 0x6C */ VECTOR velocity; // pad is the parameter with the X a walker goes to
    /* 0x7C */ s32 hitVx;
    /* 0x80 */ s32 hitVz;
    /* 0x84 */ s16 timer;
    /* 0x86 */ s16 phase;
    /* 0x88 */ s16 bounces;
    /* 0x8A */ s16 fade; // hidden while odd
} SnowProp;

// Everything else in a template is zero until the prop is placed.
#define SNOW_PROP_TILTED(model, subModel, scaleShift, drawMode, hitRadius, hitAbove, highFrom, hitState, tilt, \
                         update) \
    {model, subModel, scaleShift, 0, drawMode, 0, hitRadius, hitAbove, highFrom, hitState, {tilt}, 0, {0}, \
     update, {0}}
#define SNOW_PROP(model, subModel, scaleShift, drawMode, hitRadius, hitAbove, highFrom, hitState, update) \
    {model, subModel, scaleShift, 0, drawMode, 0, hitRadius, hitAbove, highFrom, hitState, {0}, 0, {0}, update, {0}}
// The new state of a slow rider who is low and who is high, and of a fast one.
#define SNOW_HITS(low, high, fastLow, fastHigh) {low, high, fastLow, fastHigh}
#define SNOW_HITS_TOUCH_ONLY {SNOW_EFFECT_PASS, SNOW_EFFECT_PASS, SNOW_EFFECT_PASS, SNOW_EFFECT_PASS}

// Another prop that belongs to this one, kept in a parameter.
#define SNOW_PART(prop, i) ((SnowProp*)HostPtr((prop)->init.param[i]))

// The height at which a prop lands, in the spare word of its position.
#define SNOW_PROP_GROUND(prop) ((prop)->init.pos.pad)

SnowProp g_SnowProps[SNOW_MAX_PROPS];
s16 g_SnowPropSlot; // slot to try first

static inline SnowProp* SnowAllocProp(void) {
    SnowProp* prop;
    s32 slot;
    s32 i;

    slot = g_SnowPropSlot;
    for (i = SNOW_MAX_PROPS - 1; i != -1; i--) {
        prop = &g_SnowProps[slot];
        if (!prop->active) {
            g_SnowPropSlot = (slot + 1) & (SNOW_MAX_PROPS - 1);
            return prop;
        }
        slot = (slot + 1) & (SNOW_MAX_PROPS - 1);
    }
    return NULL;
}

// A kept prop stays when the rider passes its section.
#define SNOW_PROP_ACTIVE 1
#define SNOW_PROP_KEPT 2

static inline void SnowInitProp(SnowProp* prop, s16 section, SnowPropInit* init) {
    prop->hitFlags = 0;
    prop->section = section;
    prop->init = *init;
    prop->velocity.vx = 0;
    prop->velocity.vy = 0;
    prop->velocity.vz = 0;
    prop->velocity.pad = 0;
    prop->timer = 0;
    prop->phase = 0;
    prop->bounces = 0;
    prop->fade = 0;
}

static inline void SnowFadeAfterHit(SnowProp* prop) {
    if (prop->timer++ > SNOW_FADE_DELAY && prop->fade++ > SNOW_FADE_FRAMES) {
        prop->active = 0;
    }
}

#ifdef SNOW_SECOND_COURSE
static inline SnowProp* SnowSpawnPropAs(s16 section, SnowPropInit* init, s32 active) {
    SnowProp* prop = SnowAllocProp();

    if (prop) {
        prop->active = active;
        SnowInitProp(prop, section, init);
    }
    return prop;
}
#else
// Without an argument for the constant, which would give the functions of the first game other registers.
static inline SnowProp* SnowSpawnProp(s16 section, SnowPropInit* init) {
    SnowProp* prop = SnowAllocProp();

    if (prop) {
        prop->active = SNOW_PROP_ACTIVE;
        SnowInitProp(prop, section, init);
    }
    return prop;
}
#endif

void SnowPropFlyApart(SnowProp* prop);
void SnowPropFadeOut(SnowProp* prop);
void SnowPropIcicleWait(SnowProp* prop);
void SnowPropIcicleDrop(SnowProp* prop);
void SnowPropBallWait(SnowProp* prop);
void SnowPropBallBounce(SnowProp* prop);
void SnowPropFigureIdle(SnowProp* prop);
void SnowPropObstacle(SnowProp* prop);
void SnowPropIgloo(SnowProp* prop);
void SnowPropSway(SnowProp* prop);
void SnowPropWobble(SnowProp* prop);

#ifndef SNOW_SECOND_COURSE
void SnowSpawnThrown(s16 section, s32 angle, VECTOR* pos, VECTOR* velocity);

// Moving obstacles on the way down from Icicle Inn.
void SnowPropWalkBounce(SnowProp* prop);
void SnowPropWalkWait(SnowProp* prop);
void SnowPropHitSpinFly(SnowProp* prop);
void SnowPropWalkerFade(SnowProp* prop);
void SnowPropWalkTurnDir(SnowProp* prop);
void SnowPropWalkPatrol(SnowProp* prop);
void SnowPropWalkTurnHop(SnowProp* prop);
void SnowPropHopWait(SnowProp* prop);
void SnowPropWalkBlock(SnowProp* prop);
void SnowPropWalkTurnWait(SnowProp* prop);
#endif

#endif

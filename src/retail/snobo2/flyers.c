//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

// A circler flies around X and Z. The phase of both kinds is in bounces.
enum { FLYER_X, FLYER_Z, FLYER_Y, FLYER_SPIN };

s32 SnowFlyerHit(SnowProp* prop);
void SnowFlyerLeave(SnowProp* prop);
void SnowCircler(SnowProp* prop);
void SnowHoverer(SnowProp* prop);

SnowPropInit g_SnowCirclerInit = {
    SNOW_MODEL_FLYER, 0, 0, 0, SNOW_DRAW_G3_SEMI_TRANS, 0, 0x60, 0xC0, 0xA0,
    SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), {0}, 0, {0}, SnowCircler, {[FLYER_SPIN] = 32},
};
SnowPropInit g_SnowHovererInit = SNOW_PROP(SNOW_MODEL_FLYER, 0, 0, SNOW_DRAW_G3_SEMI_TRANS, 0x60, 0xC0, 0xA0,
                                           SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowHoverer);

void SnowSpawnCircler(s16 section, SnowKindSpot* spot) {
    SnowProp* prop;

    if (!g_SnowTimeTrial) {
        SnowPlaceInit(&g_SnowCirclerInit, section, &spot->spot);
        prop = SnowSpawnPropAs(section, &g_SnowCirclerInit, SNOW_PROP_ACTIVE);
        prop->bounces = spot->kind;
        prop->init.param[FLYER_X] = prop->init.pos.vx;
        prop->init.param[FLYER_Z] = prop->init.pos.vz;
        prop->init.param[FLYER_Y] = prop->init.pos.vy - SNOW_UNITS(96);
    }
}

void SnowCircler(SnowProp* prop) {
    s32 angle;

    if (!SnowFlyerHit(prop)) {
        angle = (prop->phase << 5) + prop->bounces;
        prop->init.pos.vx = rsin(angle) * 0x1C0 + prop->init.param[FLYER_X];
        prop->init.pos.vz = rcos(angle) * 0x1C0 + prop->init.param[FLYER_Z];
        prop->init.pos.vy = 0; // the original clears it before it sets it below
        prop->init.rot.vy += 0x20;
        prop->init.rot.pad = 0;
        prop->init.pos.vy = (rsin((prop->phase << 6) + prop->bounces) << 6) + prop->init.param[FLYER_Y];
        prop->phase++;
    }
}

// Tells whether the prop has stopped flying its usual way.
inline s32 SnowFlyerHit(SnowProp* prop) {
    if (prop->timer) {
        if (prop->timer++ > SNOW_FADE_DELAY) {
            if (prop->fade++ > SNOW_FADE_FRAMES) {
                prop->active = 0;
                return 1;
            }
        }
    } else if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->timer = 0; // it is 0 already, but the original writes it
            prop->init.hitRadius = 0;
            prop->velocity.vx = prop->hitVx;
            prop->velocity.vz = prop->hitVz;
            prop->init.update = SnowFlyerLeave;
            SnowPlaySfx(2, SNOW_SFX_KNOCK_AWAY, 0);
            return 1;
        }
        prop->timer = 1;
    }
    return 0;
}

// Spins faster and faster while it rises.
void SnowFlyerLeave(SnowProp* prop) {
    SnowFadeAfterHit(prop);
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz += prop->velocity.vz;
    prop->velocity.vy -= 0xC00;
    prop->init.pos.vy = prop->velocity.vy + prop->init.pos.vy;
    prop->init.rot.pad = 0;
    prop->init.rot.vy += prop->init.param[FLYER_SPIN];
    if (prop->init.param[FLYER_SPIN] < 0) {
        prop->init.param[FLYER_SPIN] -= 4;
    } else {
        prop->init.param[FLYER_SPIN] += 4;
    }
}

void SnowSpawnHoverer(s16 section, SnowHovererSpot* spot) {
    SnowProp* prop;

    if (!g_SnowTimeTrial) {
        SnowPlaceInit(&g_SnowHovererInit, section, &spot->spot);
        prop = SnowSpawnPropAs(section, &g_SnowHovererInit, SNOW_PROP_ACTIVE);
        prop->bounces = spot->phase;
        prop->init.param[FLYER_SPIN] = spot->spin;
        prop->init.param[FLYER_Y] = prop->init.pos.vy - (spot->height << 12);
    }
}

void SnowHoverer(SnowProp* prop) {
    if (!SnowFlyerHit(prop)) {
        prop->init.pos.vy = (rsin((prop->phase++ << 5) + prop->bounces) << 5) + prop->init.param[FLYER_Y];
        prop->init.rot.pad = 0;
        prop->init.rot.vy += prop->init.param[FLYER_SPIN];
    }
}

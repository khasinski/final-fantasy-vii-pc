//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

void SnowHopperWait(SnowProp* prop);
void SnowHopperJump(SnowProp* prop);
void SnowHopperHit(SnowProp* prop);
void SnowHopperThrown(SnowProp* prop);

SnowPropInit g_SnowHopperInit = SNOW_PROP(0, SNOW_MODEL_LEGS_STAND, 0, SNOW_DRAW_G3, 0x40, 0x140, 0x100,
                                          SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowHopperWait);

void SnowSpawnHopper(s16 section, SnowKindSpot* spot) {
    if (!g_SnowTimeTrial) {
        g_SnowHopperInit.model = spot->kind + SNOW_MODEL_HOPPER;
        SnowPlaceInit(&g_SnowHopperInit, section, &spot->spot);
        g_SnowHopperInit.pos.pad = g_SnowHopperInit.pos.vy;
        SnowSpawnPropAs(section, &g_SnowHopperInit, SNOW_PROP_ACTIVE);
    }
}

void SnowHopperWait(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            SnowHopperHit(prop);
            return;
        }
        prop->init.update = SnowPropFallen;
    }
    if (prop->timer++ >= 16) {
        prop->velocity.vy = -0x10000;
        prop->init.update = SnowHopperJump;
    }
}

void SnowHopperJump(SnowProp* prop) {
    s32 y;

    if (prop->hitFlags & SNOW_HIT_FAST) {
        SnowHopperHit(prop);
        return;
    }
    prop->velocity.vy += SNOW_GRAVITY;
    y = prop->velocity.vy;
    y += prop->init.pos.vy;
    prop->init.pos.vy = y;
    if (y > SNOW_PROP_GROUND(prop)) {
        prop->init.subModel = SNOW_MODEL_LEGS_STAND;
        prop->timer = 0;
        prop->init.update = SnowHopperWait;
        prop->init.pos.vy = SNOW_PROP_GROUND(prop);
    } else {
        prop->init.subModel = SNOW_MODEL_LEGS_THROWN;
    }
}

void SnowHopperHit(SnowProp* prop) {
    prop->active = SNOW_PROP_KEPT;
    prop->timer = 0;
    prop->init.hitRadius = 0;
    prop->velocity.vx = prop->hitVx;
    prop->velocity.vy = -0x20000;
    prop->velocity.vz = prop->hitVz;
    prop->init.update = SnowHopperThrown;
    SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
}

void SnowHopperThrown(SnowProp* prop) {
    if (prop->timer++ > SNOW_FADE_DELAY) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            return;
        }
    }
    prop->init.pos.vx += prop->velocity.vx;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.pos.vy = prop->velocity.vy + prop->init.pos.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.rot.pad = 0;
    prop->init.rot.vx += 0x80;
}

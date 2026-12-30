//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"
#include "snow.h"

// param[2] counts the frames of a turn, and is the height of the ground while a walker hops. param[3] counts the frames
// of the steps, and those up to the next hop.

SnowPropInit g_SnowWalker = SNOW_PROP(SNOW_MODEL_WALKER, SNOW_MODEL_LEGS_STAND + 1, 0, SNOW_DRAW_G3, 0x50, 0x80, 0,
                                      SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_EFFECT_FALL), SnowPropWalkBounce);

u16 g_SnowWalkFrames[6] = {
    SNOW_MODEL_LEGS_STAND, SNOW_MODEL_LEGS_STAND + 1, SNOW_MODEL_LEGS_STAND + 2,
    SNOW_MODEL_LEGS_STAND, SNOW_MODEL_LEGS_STAND + 3, SNOW_MODEL_LEGS_STAND + 4,
};

SnowPropInit g_SnowPatrol = SNOW_PROP(SNOW_MODEL_WALKER, SNOW_MODEL_LEGS_STAND, 0, SNOW_DRAW_G3, 0x50, 0x80, 0,
                                      SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_EFFECT_FALL), SnowPropWalkWait);

static inline void SnowCheckWalkerHit(SnowProp* prop) {
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            prop->init.update = SnowPropHitSpinFly;
        } else {
            prop->init.update = SnowPropWalkerFade;
        }
    }
}

void SnowPropWalkBounce(SnowProp* prop) {
    SnowCheckWalkerHit(prop);
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.subModel = g_SnowWalkFrames[(prop->init.param[3]++ >> 1) % 6];
    if (abs(prop->init.param[prop->velocity.pad] - prop->init.pos.vx) <= 0x7FFF) {
        prop->velocity.pad ^= 1;
        prop->init.param[2] = 0x10;
        prop->init.update = SnowPropWalkTurnDir;
        prop->velocity.vx = -prop->velocity.vx;
        prop->velocity.vz = -prop->velocity.vz;
    }
}

void SnowPropWalkTurnDir(SnowProp* prop) {
    SnowCheckWalkerHit(prop);
    prop->init.rot.vy += (prop->velocity.pad) ? -0x80 : 0x80;
    prop->init.rot.pad = 0;
    prop->init.subModel = g_SnowWalkFrames[(prop->init.param[3]++ >> 1) % 6];
    if (--prop->init.param[2] == 0) {
        prop->init.update = SnowPropWalkBounce;
    }
}

void SnowPropHitSpinFly(SnowProp* prop) {
    if (prop->hitFlags & SNOW_HIT_FAST) {
        prop->hitFlags = 0;
        prop->velocity.vy = -0x20000;
        prop->velocity.vx = prop->hitVx;
        prop->velocity.vz = prop->hitVz;
        SnowPlaySfx(3, SNOW_SFX_BUMP, 0);
        prop->init.model = SNOW_MODEL_WALKER_EYES_OPEN;
        prop->init.subModel = SNOW_MODEL_LEGS_JUMP;
        g_SnowHitSection = prop->section;
    }
    prop->init.pos.vy += prop->velocity.vy;
    if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
        prop->active = 0;
    } else {
        prop->velocity.vy += SNOW_GRAVITY;
        prop->init.pos.vx += prop->velocity.vx;
        prop->init.pos.vz += prop->velocity.vz;
        prop->init.rot.pad = 0;
        prop->init.rot.vy += 0x100;
        prop->section = g_SnowCurSec;
    }
}

void SnowPropWalkerFade(SnowProp* prop) { SnowFadeAfterHit(prop); }

// Starts once the rider has passed the Z of the route, see SnowSpawnPatrol.
void SnowPropWalkWait(SnowProp* prop) {
    if (g_SnowRider.position.vz < prop->init.param[1]) {
        if (g_SnowRider.speed > 0x200) {
            prop->init.update = SnowPropWalkPatrol;
        } else {
            prop->init.update = SnowPropWalkBlock;
        }
    }
}

void SnowPropWalkPatrol(SnowProp* prop) {
    SnowCheckWalkerHit(prop);
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.subModel = g_SnowWalkFrames[(prop->init.param[3]++ >> 1) % 6];
    if (abs(prop->init.param[0] - prop->init.pos.vx) <= 0xFFFF) {
        prop->init.subModel = SNOW_MODEL_LEGS_STAND;
        prop->init.update = SnowPropWalkTurnHop;
        prop->init.param[2] = 8;
    }
}

void SnowPropWalkTurnHop(SnowProp* prop) {
    SnowCheckWalkerHit(prop);
    prop->init.rot.vy += (prop->velocity.vx > 0) ? -0x80 : 0x80;
    prop->init.rot.pad = 0;
    prop->init.subModel = g_SnowWalkFrames[(prop->init.param[3]++ >> 1) % 6];
    if (--prop->init.param[2] == 0) {
        prop->init.update = SnowPropHopWait;
        prop->init.param[3] = 8;
        prop->init.param[2] = prop->init.pos.vy;
    }
}

void SnowPropHopWait(SnowProp* prop) {
    if (prop->hitFlags & SNOW_HIT_FAST) {
        prop->init.hitRadius = 0;
        prop->init.update = SnowPropHitSpinFly;
        return;
    }

    if (prop->init.param[3] > 0) {
        prop->init.subModel = SNOW_MODEL_LEGS_STAND;
        if (prop->hitFlags & SNOW_HIT_TOUCHED) {
            prop->init.update = SnowPropWalkerFade;
            return;
        }
    } else if (prop->init.param[3] < 0) {
        prop->init.subModel = SNOW_MODEL_LEGS_JUMP;
        prop->init.pos.vy += prop->velocity.vy;
        prop->velocity.vy += SNOW_GRAVITY;
        if (prop->velocity.vy > 0 && prop->init.pos.vy >= prop->init.param[2]) {
            prop->init.pos.vy = prop->init.param[2];
            prop->init.param[3] = 0x10;
        }
    } else {
        if (g_SnowHitSection == prop->section) {
            prop->init.update = SnowPropWalkTurnWait;
            prop->init.param[2] = 0xE;
            prop->init.param[3] = 0;
            g_SnowHitSection = 0;
        } else {
            prop->velocity.vy = -0x8000;
        }
    }

    prop->init.param[3]--;
}

void SnowPropWalkBlock(SnowProp* prop) { SnowCheckWalkerHit(prop); }

void SnowPropWalkTurnWait(SnowProp* prop) {
    s32 t;

    SnowCheckWalkerHit(prop);
    t = prop->init.param[2]--;
    if (t > 0) {
        prop->init.rot.vy += (prop->velocity.vx > 0) ? 0x80 : -0x80;
        prop->init.rot.pad = 0;
        prop->init.subModel = g_SnowWalkFrames[(prop->init.param[3]++ >> 1) % 6];
    } else if (t >= -0xB3) {
        prop->init.subModel = SNOW_MODEL_LEGS_STAND;
    } else {
        prop->init.model = SNOW_MODEL_WALKER_EYES_OPEN;
        prop->init.param[2] = 0xC;
        prop->init.update = SnowPropWalkTurnHop;
    }
}

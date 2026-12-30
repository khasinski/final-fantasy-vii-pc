//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"
#include "yaw.h"

void SnowPropCrystal(SnowProp* prop);
void SnowPropSmallCrystal(SnowProp* prop);

SnowPropInit g_SnowCrystal = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3_GLOW, 0x40, 0x140, 0x100,
                                       SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowPropCrystal);
SnowPropInit g_SnowSmallCrystal = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3_GLOW, 0x28, 0x140, 0x100,
                                            SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowPropSmallCrystal);

// In the scratchpad while a crystal breaks. Bug: it overwrites camera.t of SnowDrawWork, with which SnowUpdateProps
// still places this crystal and the props after it in that frame.
typedef struct {
    SnowProp part;
    SnowWork work;
} SnowCrystalWork;

#define SNOW_CRYSTAL_WORK ((SnowCrystalWork*)PSX_SCRATCHPAD(0x098))

void SnowPropCrystalFly(SnowProp* prop);
void SnowPropCrystalFade(SnowProp* prop);
void SnowSplitCrystal(SnowProp* part, u16 turn, s32 angle, SnowWork* work);

// Moves the color of the crystals halfway to white and back in 32 frames.
static inline void SnowPulseCrystal(SnowProp* prop) {
    s32 phase = prop->phase++ & 0x1F;

    if (phase > 0x10) {
        phase = 0x20 - phase;
    }
    prop->init.drawFlags = phase << 7;
}

// Crystals hit at speed break into three parts. One flies the way of the rider and the others to both sides of it.
void SnowPropCrystal(SnowProp* prop) {
    SnowCrystalWork* split;

    SnowPulseCrystal(prop);
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(3, SNOW_SFX_CRYSTAL, 0);
            prop->velocity.vy = -0x20000;
            prop->init.update = SnowPropCrystalFly;
            prop->velocity.vx = prop->hitVx >> 1;
            prop->velocity.vz = prop->hitVz >> 1;
            prop->init.model++;
            split = SNOW_CRYSTAL_WORK;
            split->part = *prop;
            split->part.init.model++;
            SnowSplitCrystal(&split->part, 0, -0x300, &split->work);
            SnowSplitCrystal(&split->part, 0x800, 0x300, &split->work);
        } else {
            prop->init.update = SnowPropCrystalFade;
        }
    }
}

void SnowPropCrystalFly(SnowProp* prop) {
    SnowPulseCrystal(prop);
    prop->init.pos.vy += prop->velocity.vy;
    if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
        prop->active = 0;
    } else {
        prop->init.rot.pad = 0;
        prop->velocity.vy += SNOW_GRAVITY;
        prop->init.pos.vx += prop->velocity.vx;
        prop->init.pos.vz += prop->velocity.vz;
        prop->init.rot.vx += 0x20;
        if (prop->velocity.vy > 0x8000) {
            prop->fade++;
        }
    }
}

void SnowPropCrystalFade(SnowProp* prop) {
    if (prop->timer++ > SNOW_FADE_DELAY) {
        if (prop->fade++ > SNOW_FADE_FRAMES) {
            prop->active = 0;
            return;
        }
    }
    SnowPulseCrystal(prop);
}

// Places a copy of a part, which is turned and flies off at an angle to it.
void SnowSplitCrystal(SnowProp* part, u16 turn, s32 angle, SnowWork* work) {
    SnowProp* piece = SnowAllocProp();

    if (piece) {
        *piece = *part;
        piece->init.rot.pad = 0;
        piece->init.rot.vy = turn + piece->init.rot.vy;
        SnowYawMatrix(angle, &work->matrix);
        ApplyMatrixLV(&work->matrix, &part->velocity, &work->vector);
        piece->velocity.vx = work->vector.vx;
        piece->velocity.vz = work->vector.vz;
    }
}

void SnowPropSmallCrystal(SnowProp* prop) {
    SnowPulseCrystal(prop);
    if (prop->hitFlags) {
        if (prop->hitFlags & SNOW_HIT_FAST) {
            prop->init.hitRadius = 0;
            SnowPlaySfx(3, SNOW_SFX_CRYSTAL, 0);
            prop->velocity.vy = -0x20000;
            prop->init.update = SnowPropCrystalFly;
            prop->velocity.vx = prop->hitVx >> 1;
            prop->velocity.vz = prop->hitVz >> 1;
        } else {
            prop->init.update = SnowPropCrystalFade;
        }
    }
}

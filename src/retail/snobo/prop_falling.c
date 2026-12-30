//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "sections.h"
#include "tmd.h"
#include <libc.h>

void SnowPropBoulderWait(SnowProp* prop);
void SnowPropBoulderRoll(SnowProp* prop);

SnowPropInit g_SnowIcicle = SNOW_PROP(
    0, 0, 0, SNOW_DRAW_G3, 0, 0, 0, SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH_BACK), SnowPropIcicleWait);
s16 g_SnowBallSfxFrame = 0; // when the last thump was played, and how loud
s16 g_SnowBallSfxVolume = 0;
s32 g_SnowUnusedBallWord = 0; // no code of any release reads it, so the type is a guess
SnowPropInit g_SnowBall = SNOW_PROP(SNOW_MODEL_BALL, 0, 0, SNOW_DRAW_G3, 0, 0x80, 0x80,
                                    SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowPropBallWait);
s16 g_SnowBallSpeed[4] = {-16, 16, -20, 20};
SnowPropInit g_SnowBoulder = SNOW_PROP(
    SNOW_MODEL_BALL, 0, 0, SNOW_DRAW_G3, 0, 0x80, 0x80,
    SNOW_HITS(SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH_BACK, SNOW_EFFECT_FALL, SNOW_STATE_CRASH), SnowPropBoulderWait);
// The four paths of the boulders.
SnowPos g_SnowBoulderSpeed[4] = {
    {-70848, 8096, 20672},
    {8320, 8096, -73536},
    {-85584, 12557, -4850},
    {-19509, 12611, -83833},
};
s16 g_SnowBoulderAngle[4] = {0x478, -8, 0x378, 0xF8};
u16 g_SnowBoulderFrames[2] = {128, 152}; // how long a boulder rolls, for each pair of paths
u16 g_SnowBoulderSpin[4] = {0x48, 0x48, 0x60, 0x60};

void SnowSpawnIcicle(s16 section, s32 angle, s16 kind, SnowIciclePos* pos) {
    if (kind & SNOW_ICICLE_FIXED) {
        g_SnowIcicle.update = NULL;
        g_SnowIcicle.hitRadius = 0;
    } else {
        g_SnowIcicle.update = SnowPropIcicleWait;
    }
    g_SnowIcicle.model = (kind & SNOW_ICICLE_LARGE) + SNOW_MODEL_STALACTITE;
    g_SnowIcicle.rot.vy = angle;
    g_SnowIcicle.pos.vx = pos->pos.x;
    g_SnowIcicle.pos.vy = pos->pos.y - pos->height;
    g_SnowIcicle.pos.pad = pos->pos.y + SNOW_UNITS(32);
    g_SnowIcicle.pos.vz = pos->pos.z;
    g_SnowIcicle.param[0] = kind;
    SnowSpawnProp(section, &g_SnowIcicle);
}

void SnowPropBallBounce(SnowProp* prop) {
    s16 left;
    s16 volume;

    left = prop->timer--;
    if (left == 0) {
        if (prop->phase) {
            prop->active = 0;
        } else {
            prop->init.hitRadius = 0;
            prop->timer = (rand() & 0x1F) + 8;
            prop->init.update = SnowPropBallWait;
            prop->fade = -1;
        }
        return;
    }
    if (left < 16) {
        prop->fade++;
    }
    if (prop->hitFlags) {
        prop->hitFlags = 0;
        prop->init.hitRadius = 0;
        prop->phase = 1;
        SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
    }
    prop->init.rot.pad = 0;
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.pos.vy += prop->velocity.vy;
    prop->velocity.vy += SNOW_GRAVITY;
    prop->init.rot.vz += -prop->velocity.vx >> 11;
    if (prop->init.pos.vy > SNOW_PROP_GROUND(prop)) {
        prop->init.pos.vy = SNOW_PROP_GROUND(prop);
        prop->velocity.vy = -prop->velocity.vy >> 1;
        if (prop->bounces++ < 3) {
            volume = (7 - (prop->section - g_SnowCurSec)) << 4;
            if (volume >= g_SnowBallSfxVolume || (s16)g_SnowFrameCounter - g_SnowBallSfxFrame > 10) {
                g_SnowBallSfxVolume = volume;
                g_SnowBallSfxFrame = g_SnowFrameCounter;
                SnowPlaySfx(4, SNOW_SFX_THUD, volume);
            }
        }
    }
}

// Snowballs roll across the course from its right or left side, again and again. The kind is a sum of SNOW_BALL_*.
void SnowSpawnSnowball(s16 section, s32 angle, s16 kind, SnowPos* pos) {
    SnowProp* prop;
    s32 delta;

    delta = kind & SNOW_BALL_FROM_RIGHT ? -SNOW_UNITS(192) : SNOW_UNITS(192);
    g_SnowBall.rot.vy = angle;
    g_SnowBall.param[0] = delta + pos->x;
    g_SnowBall.param[1] = pos->y - SNOW_UNITS(1024);
    g_SnowBall.param[2] = delta + pos->z;
    g_SnowBall.pos.pad = pos->y - SNOW_UNITS(128);
    g_SnowBall.param[3] = kind & SNOW_BALL_FAST ? 0x68 : 0x90;
    prop = SnowSpawnProp(section, &g_SnowBall);
    delta = g_SnowBallSpeed[kind] << 12;
    prop->velocity.vx = delta;
    prop->velocity.vz = delta;
    prop->fade = -1;
}

void SnowSpawnBoulder(s16 section, s16 path, SnowPos* pos) {
    SnowProp* prop;

    g_SnowBoulder.rot.vy = g_SnowBoulderAngle[path];
    g_SnowBoulder.param[0] = pos->x;
    g_SnowBoulder.param[1] = pos->y - SNOW_UNITS(128);
    g_SnowBoulder.param[2] = pos->z;
    g_SnowBoulder.param[3] = path;
    prop = SnowSpawnProp(section, &g_SnowBoulder);
    prop->velocity.vx = g_SnowBoulderSpeed[path].x;
    prop->velocity.vy = g_SnowBoulderSpeed[path].y;
    prop->velocity.vz = g_SnowBoulderSpeed[path].z;
    prop->fade = -1;
}

void SnowPropBoulderWait(SnowProp* prop) {
    if (prop->section - g_SnowCurSec < 4) {
        if (--prop->timer != -1) {
            prop->fade = -1;
            return;
        }
        prop->init.hitRadius = 0xA0;
        prop->init.pos.vx = prop->init.param[0];
        prop->init.pos.vy = prop->init.param[1];
        prop->init.pos.vz = prop->init.param[2];
        prop->timer = g_SnowBoulderFrames[prop->init.param[3] >> 1];
        prop->fade = 0;
        prop->init.update = SnowPropBoulderRoll;
    }
}

void SnowPropBoulderRoll(SnowProp* prop) {
    s16 t;

    if (prop->hitFlags) {
        prop->hitFlags = 0;
        prop->init.hitRadius = 0;
        prop->phase = 1;
        SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
    }
    t = prop->timer--;
    if (t == 0) {
        if (prop->phase) {
            prop->active = 0;
        } else {
            prop->hitFlags = 0;
            prop->init.update = SnowPropBoulderWait;
            prop->timer = (rand() & 0x1F) + 8;
        }
    } else if (t < 0x10) {
        prop->fade++;
    }
    prop->init.pos.vx += prop->velocity.vx;
    prop->init.pos.vy += prop->velocity.vy;
    prop->init.pos.vz += prop->velocity.vz;
    prop->init.rot.vx += g_SnowBoulderSpin[prop->init.param[3]];
    prop->init.rot.pad = 0;
}

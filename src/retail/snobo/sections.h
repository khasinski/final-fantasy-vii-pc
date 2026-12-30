#ifndef RETAIL_SNOW_SECTIONS_H
#define RETAIL_SNOW_SECTIONS_H

#include "fall.h"
#include "prims.h"
#include "props.h"
#include "snow.h"
#include <libgpu.h>

// What a section of the course places when it is drawn for the first time in a run.

typedef struct {
    SnowPos pos; // of the ground below
    s32 height;
} SnowIciclePos;

typedef struct {
    s16 x, y, z;
} SnowOffset;

// Kinds of icicles and of the balls that roll across the course, which may be added up.
enum { SNOW_ICICLE_LARGE = 1, SNOW_ICICLE_FIXED = 2 }; // a fixed one never drops
enum { SNOW_BALL_FROM_RIGHT = 1, SNOW_BALL_FAST = 2 };

extern SnowPropInit g_SnowBalloon, g_SnowJumper, g_SnowFigure, g_SnowLog, g_SnowRock, g_SnowIgloo, g_SnowPillar;
extern SnowPropInit g_SnowWarningSign, g_SnowCrystal, g_SnowSmallCrystal, g_SnowWalker, g_SnowPatrol, g_SnowRowTree;
extern s16 g_SnowWarningSignModel;

void SnowPropHitCheck(SnowProp* prop);
void SnowPropJumpBob(SnowProp* prop);
void SnowSpawnIcicle(s16 section, s32 angle, s16 kind, SnowIciclePos* pos);
void SnowSpawnSnowball(s16 section, s32 angle, s16 kind, SnowPos* pos);
void SnowSpawnBoulder(s16 section, s16 path, SnowPos* pos);
void SnowSpawnTreeRow(s32 section);

// Turns a template and moves it to its place.
static inline void SnowPlaceInit(SnowPropInit* init, s32 angle, SnowPos* pos) {
    init->rot.vy = angle;
    init->pos.vx = pos->x;
    init->pos.vy = pos->y;
    init->pos.vz = pos->z;
}

static inline void SnowSpawnBalloon(s16 section, s32 angle, SnowPos* pos, s32 kind) {
    g_SnowBalloon.param[0] = kind;
    g_SnowBalloon.model = SNOW_MODEL_BALLOON;
    g_SnowBalloon.drawFlags = getClut(0, kind + SNOW_BALLOON_CLUT_Y) + SNOW_SEMI_TRANS;
    g_SnowBalloon.rot.vy = angle;
    g_SnowBalloon.pos.vx = pos->x;
    g_SnowBalloon.pos.vy = pos->y - SNOW_UNITS(160);
    g_SnowBalloon.pos.vz = pos->z;
    SnowSpawnProp(section, &g_SnowBalloon);
}

static inline void SnowSpawnJumperAs(s16 section, s32 model, s32 angle, SnowPos* pos, SnowPropUpdate update) {
    g_SnowJumper.model = model;
    g_SnowJumper.rot.vy = angle;
    g_SnowJumper.update = update;
    g_SnowJumper.pos.vx = pos->x;
    g_SnowJumper.pos.vy = g_SnowJumper.pos.pad = pos->y;
    g_SnowJumper.pos.vz = pos->z;
    SnowSpawnProp(section, &g_SnowJumper);
}

static inline void SnowSpawnLoose(s16 section, s32 model, s32 angle, SnowPos* pos) {
    SnowSpawnJumperAs(section, model, angle, pos, SnowPropHitCheck);
}

static inline void SnowSpawnJumper(s16 section, s32 model, s32 angle, SnowPos* pos) {
    SnowSpawnJumperAs(section, model, angle, pos, SnowPropJumpBob);
}

static inline void SnowSpawnFigure(s16 section, s32 model, s32 angle, SnowPos* pos) {
    g_SnowFigure.model = model;
    SnowPlaceInit(&g_SnowFigure, angle, pos);
    SnowSpawnProp(section, &g_SnowFigure);
}

static inline void SnowSpawnLog(s16 section, s32 model, s32 angle, SnowPos* pos) {
    g_SnowLog.model = model;
    SnowPlaceInit(&g_SnowLog, angle, pos);
    SnowSpawnProp(section, &g_SnowLog);
}

static inline void SnowSpawnRock(s16 section, s32 model, s32 angle, SnowPos* pos) {
    g_SnowRock.model = model;
    SnowPlaceInit(&g_SnowRock, angle, pos);
    SnowSpawnProp(section, &g_SnowRock);
}

static inline void SnowSpawnIgloo(s16 section, s32 angle, SnowPos* pos) {
    SnowPlaceInit(&g_SnowIgloo, angle, pos);
    SnowSpawnProp(section, &g_SnowIgloo);
}

static inline void SnowSpawnPillar(s16 section, s32 angle, SnowPos* pos) {
    SnowPlaceInit(&g_SnowPillar, angle, pos);
    SnowSpawnProp(section, &g_SnowPillar);
}

static inline void SnowSpawnWarningSign(s16 section, s32 angle, SnowPos* pos) {
    g_SnowWarningSign.model = g_SnowWarningSignModel;
    SnowPlaceInit(&g_SnowWarningSign, angle, pos);
    SnowSpawnProp(section, &g_SnowWarningSign);
}

static inline void SnowSpawnCrystal(s16 section, s32 model, s32 angle, SnowPos* pos) {
    g_SnowCrystal.model = model;
    g_SnowCrystal.rot.vy = angle;
    g_SnowCrystal.pos.vx = pos->x;
    g_SnowCrystal.pos.vz = pos->z;
    g_SnowCrystal.pos.vy = pos->y;
    g_SnowCrystal.pos.pad = pos->y + SNOW_UNITS(1024);
    SnowSpawnProp(section, &g_SnowCrystal);
}

static inline void SnowSpawnSmallCrystal(s16 section, s32 model, s32 angle, SnowPos* pos) {
    g_SnowSmallCrystal.pos.vx = pos->x;
    g_SnowSmallCrystal.model = model;
    g_SnowSmallCrystal.rot.vy = angle;
    g_SnowSmallCrystal.pos.vy = pos->y;
    g_SnowSmallCrystal.pos.vz = pos->z;
    g_SnowSmallCrystal.pos.pad = pos->y + SNOW_UNITS(1024);
    SnowSpawnProp(section, &g_SnowSmallCrystal);
}

// A route holds the start (x, y, z), the X of both turning points, the speed
// (x, z) and which of the two points comes first.
static inline void SnowSpawnWalker(s16 section, s32 angle, s32* route) {
    SnowProp* prop;

    g_SnowWalker.rot.vy = angle;
    g_SnowWalker.pos.vx = route[0];
    g_SnowWalker.pos.vy = route[1];
    g_SnowWalker.pos.pad = route[1] + SNOW_UNITS(1536);
    g_SnowWalker.pos.vz = route[2];
    g_SnowWalker.param[0] = route[3];
    g_SnowWalker.param[1] = route[4];
    prop = SnowSpawnProp(section, &g_SnowWalker);
    prop->velocity.vx = route[5];
    prop->velocity.vz = route[6];
    prop->velocity.pad = route[7];
}

// A route holds the start (x, y, z), the X where the walk ends, the Z that the rider has to pass before it begins and
// the speed (x, z). It never begins if the rider is slow there. The compiler needs an array here and for the walkers:
// with a struct it stores the start in another order.
static inline void SnowSpawnPatrol(s16 section, s32 angle, s32* route) {
    SnowProp* prop;

    g_SnowPatrol.rot.vy = angle;
    g_SnowPatrol.pos.vx = route[0];
    g_SnowPatrol.pos.vy = route[1];
    g_SnowPatrol.pos.pad = route[1] + SNOW_UNITS(1536);
    g_SnowPatrol.pos.vz = route[2];
    g_SnowPatrol.param[0] = route[3];
    g_SnowPatrol.param[1] = route[4];
    prop = SnowSpawnProp(section, &g_SnowPatrol);
    prop->velocity.vx = route[5];
    prop->velocity.vz = route[6];
}

#endif

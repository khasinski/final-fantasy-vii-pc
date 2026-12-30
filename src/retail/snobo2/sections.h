#ifndef RETAIL_SNOW2_SECTIONS_H
#define RETAIL_SNOW2_SECTIONS_H

#define SNOW_SECOND_COURSE
#include "../snobo/fall.h"
#include "../snobo/prims.h"
#include "../snobo/props.h"
#include "../snobo/region.h"
#include "../snobo/snow.h"
#include "../snobo/tile.h"
#include "../snobo/yaw.h"

// A time trial begins with a balloon that speeds the rider up if the best time of the course is below this. The times
// have a decimal digit in every four bits.
#ifdef SNOW_PAL
#define SNOW_TRIAL_TIME1 0x1180000
#define SNOW_TRIAL_TIME2 0x1450000
#define SNOW_TRIAL_TIME3 0x1540000
#else
#define SNOW_TRIAL_TIME1 0x1050000
#define SNOW_TRIAL_TIME2 0x1200000
#define SNOW_TRIAL_TIME3 0x1350000
#endif

// Where a section places its props, relative to the origin of the section.
typedef struct {
    s16 angle;
    s16 x, y, z;
} SnowSpot;

#define SNOW_ARROW_LEFT 0 // the kind of a hopper: its model shows this arrow
#define SNOW_ARROW_RIGHT 1

// What comes out of an igloo that breaks, by the kind of its spot. The kind 0 stands for nothing, but some sections let
// one of the racers wait in the same place.
enum { SNOW_IGLOO_AMBUSHER = 1, SNOW_IGLOO_THROWN_RACER, SNOW_IGLOO_RUNNER_LEFT, SNOW_IGLOO_RUNNER_RIGHT };

typedef struct {
    SnowSpot spot;
    s16 kind; // SNOW_BALLOON_*, SNOW_IGLOO_* or SNOW_ARROW_*, which tree or figure, 1 for a large rock, or an angle
} SnowKindSpot;

typedef struct {
    SnowSpot spot;
    s16 model, subModel;
} SnowModelSpot;

typedef struct {
    SnowSpot spot;
    s16 phase;
    s16 distance; // how far the racer goes along Z before losing the balance
} SnowRacerSpot;

typedef struct {
    SnowSpot spot;
    s16 height;
    s16 large;
    s16 fixed;
    s16 pad0E;
} SnowIcicleSpot;

typedef struct {
    SnowSpot spot;
    s16 height;
    s16 spin;
    s16 phase;
} SnowHovererSpot;

typedef struct {
    SnowSpot spot;
    s16 phase;
    s16 turnShift;
    s16 speedShift;
    s16 large;
} SnowRollerSpot;

// X in whole world units, as the racers compare it: shifted without the sign.
#define SNOW_WHOLE_X(x) ((s32)((u32)SNOW_UNITS(x) >> 12))

// The sections 142 to 199 of the first course run downhill along Z at a constant slope.
#define SNOW_SLOPE_START 45122
#define SNOW_SECTION_AT(z) ((((z) >> 12) - SNOW_SLOPE_START) / 1483 + 142)
#define SNOW_SLOPE_Y(z) (((((z) >> 12) - SNOW_SLOPE_START) * 22629 / 84531 + 68150) << 12)
#define SNOW_SLOPE_TILT -170 // the angle of the slope, for props that stand on it

void SnowPropFallen(SnowProp* prop);

void SnowSpawnModel(s16 section, SnowModelSpot* spot);
void SnowSpawnBalloon(s16 section, SnowKindSpot* spot);
void SnowSpawnPillar(s16 section, SnowSpot* spot);
void SnowSpawnLoose(s16 section, SnowKindSpot* spot);
void SnowSpawnFigure(s16 section, SnowKindSpot* spot);
void SnowSpawnHopper(s16 section, SnowKindSpot* spot);
void SnowSpawnTreePlusZ(s16 section, SnowKindSpot* spot);
void SnowSpawnTreeMinusZ(s16 section, SnowKindSpot* spot);
void SnowSpawnIgloo(s16 section, SnowKindSpot* spot);
void SnowSpawnRock(s16 section, SnowKindSpot* spot);
void SnowSpawnCircler(s16 section, SnowKindSpot* spot);
void SnowSpawnCactus(s16 section, SnowSpot* spot);
void SnowSpawnSnowboarderAcross(s16 section, SnowSpot* spot);
void SnowSpawnSleigherAcross(s16 section, SnowSpot* spot);
void SnowSpawnSnowboarder(s16 section, SnowRacerSpot* spot);
void SnowSpawnSleigher(s16 section, SnowRacerSpot* spot);
void SnowSpawnIcicle(s16 section, SnowIcicleSpot* spot);
void SnowSpawnHoverer(s16 section, SnowHovererSpot* spot);
void SnowSpawnRoller(s16 section, SnowRollerSpot* spot);

// Turns and moves a template to a spot of the section.
static inline void SnowPlaceInit(SnowPropInit* init, s16 section, SnowSpot* spot) {
    SnowPoint* origin;

    init->rot.vy = spot->angle;
    origin = &g_SnowSectionOrigins[section];
    init->pos.vx = (spot->x + origin->x) << 12;
    init->pos.vy = (spot->y + origin->y) << 12;
    init->pos.vz = (spot->z + origin->z) << 12;
}

// The rider hits the arch of snow when jumping at the wrong height.
static inline void SnowCheckArch(s32 section) {
    s32 height;
    s32 state;

    if (section == g_SnowCurSec && g_SnowPolyIdx >= 2 * SNOW_ROW_POLYS && g_SnowPolyIdx < 4 * SNOW_ROW_POLYS &&
        g_SnowRider.state.bytes[0] != SNOW_STATE_CRASH && g_SnowRider.state.bytes[0] != SNOW_STATE_CRASH_BACK) {
        height = (g_SnowRider.ground - g_SnowRider.position.vy) >> 12;
        if (height >= 256) {
            if (height < 448) {
                state = SNOW_STATE_CRASH_BACK;
            } else if (height < 456) {
                state = SNOW_STATE_CRASH;
            } else {
                return;
            }
            g_SnowRider.state.value = state;
            SnowPlaySfx(2, SNOW_SFX_PROP_HIT, 0);
        }
    }
}

void SnowSpawnAmbusher(SnowProp* prop);
void SnowSpawnThrownRacer(SnowProp* prop);
void SnowSpawnHiddenRacer(SnowProp* prop, s32 right);

s16 SnowRunFrame(s32 step);

#endif

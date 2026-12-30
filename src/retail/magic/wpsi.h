#ifndef MAGIC_WPSI_H
#define MAGIC_WPSI_H

#include "point_trail.h"
#include "weapon_throw.h"

#ifndef TRAIL_COUNT
#define TRAIL_COUNT 2
#endif

// The ribbon turns about its trail, so two of them make a helix.
typedef struct {
    CVECTOR farColor;
    CVECTOR color;
    s32 angle;
    s32 spin;  // in one frame
    s32 twist; // from one point to the next
    s32 pad14;
    s32 height;     // how far the ribbon lies from its trail; negative: up, before the turn
    s32 heightStep; // from one point to the next
    s32 pad20;
    s32 width; // half of it, as an angle
    s32 widthStep;
    s32 pad2C;
    s32 reach; // how far behind its trail the ribbon lies; negative: in front of it
} MagicTrailStyle;

// Scratchpad work area
typedef struct {
    s32 pad0;
    s32 depthCue;
    s32 depth;
    s32 flag;
    SVECTOR newest;   // where the weapon is
    SVECTOR previous; // where it was a frame before
    SVECTOR middle;   // between the two
    u8 pad28[8];
    SVECTOR edges[2];
    s32 points[2]; // SXY
    s32 lastPoints[2];
    s32 lastDepth;
    ColorWord color;
    ColorWord faded;
    ColorWord lastFaded;
    s32 height;
    s32 pad64;
    s32 width;
    s32 pad6C;
    SVECTOR angles;
    MATRIX facing;
    MATRIX roll;
    VECTOR direction;
    VECTOR axis;
} MagicTrailWork;

#define TRAIL_WORK ((MagicTrailWork*)PSX_SCRATCHPAD(0x000))

SVECTOR g_MagicThrowPos;
SVECTOR g_MagicThrowLastPos;
MagicTrail g_MagicTrails[TRAIL_COUNT];
SVECTOR g_MagicTrailPoints[TRAIL_COUNT][TRAIL_LENGTH];
MagicTrailStyle g_MagicTrailStyles[TRAIL_COUNT];

void MagicProjectEdge(MagicTrailWork* work, SVECTOR* left, SVECTOR* right);
void MagicClearTrails(void);
void MagicDrawTrail(void);
void MagicAddTrailSegment(MagicTrailWork* work, s32 step, s32 count);

#endif

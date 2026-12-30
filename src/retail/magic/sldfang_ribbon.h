#ifndef MAGIC_SLDFANG_RIBBON_H
#define MAGIC_SLDFANG_RIBBON_H

#include "sldfang_ribbons.h"

#define RIBBON_WORK ((MagicRibbonWork*)PSX_SCRATCHPAD(0x000))

typedef struct {
    s32 width; // half of it, as an angle
    s32 radius;
} MagicRibbonEdge;

// In the scratchpad.
typedef struct {
    s32 pad0;
    s32 depthCue;
    s32 depth;
    s32 flag;
    SVECTOR newest;   // where the head is
    SVECTOR previous; // the last point of the trail so far
    SVECTOR middle;   // between the two
    u8 pad28[8];
    SVECTOR edges[2];
    s32 points[2]; // SXY
    u8 pad48[0x48];
    s32 lastPoints[2];
    u8 pad98[0x48];
    s32 lastDepth;
    ColorWord color;
    ColorWord faded;
    ColorWord lastFaded;
    u8 padF0[0x10];
    SVECTOR angles;
    MATRIX turn;
    VECTOR direction;
} MagicRibbonWork;

extern VECTOR g_MagicBackward;                                      // a model that is not turned faces the other way
extern MagicRibbonEdge g_MagicRibbonShape[TRAIL_LENGTH];            // the first is not read
extern MagicRibbonEdge g_MagicShortRibbonShape[SHORT_TRAIL_LENGTH]; // the same

void MagicProjectEdge(MagicRibbonWork* work, SVECTOR* left, SVECTOR* right);
void MagicAddTrailSegment(MagicRibbonWork* work, s32 step, s32 count);

#endif

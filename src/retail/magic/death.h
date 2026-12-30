#ifndef RETAIL_MAGIC_DEATH_H
#define RETAIL_MAGIC_DEATH_H

#include "effect.h"

#define DEATH_BLADES 16
#define DEATH_SLASHES 8 // of the blades a swing keeps
#define DEATH_PUFFS 144

// The two ends of the scythe's blade in one frame.
typedef struct {
    SVECTOR grip;
    SVECTOR tip;      // pad: in use
    VECTOR direction; // from the reaper, only set for the sweep
} MagicDeathBlade;

MagicDeathBlade g_MagicDeathBlades[DEATH_BLADES];
s32 g_MagicDeathBladeWrite;
s32 g_MagicDeathBladeRead;
s32 g_MagicDeathBladeCount;
SVECTOR g_MagicDeathPos;

#define DEATH_POINTS 9 // along a blade

enum { TRAIL_DARK, TRAIL_COLOR, TRAIL_LAST_COLOR };

// Works out the trail between two blades, in the scratchpad.
typedef struct {
    s32 pad0;
    s32 depthCue;
    s32 depth;
    s32 flag;
    SVECTOR grip; // these two relative to the middle of the swing
    SVECTOR tip;
    SVECTOR lastGrip;
    SVECTOR lastTip;
    s32 points[10];
    s32 depths[10];
    s32 lastPoints[10];
    s32 lastDepths[10];
    s32 lastDepth;
    ColorWord colors[3]; // of the oldest blade, of this one and of the one before
    s32 gripRadius;
    s32 tipRadius;
    s32 gripStep;
    s32 tipStep;
    MATRIX rotation;
    VECTOR direction;
    VECTOR nextDirection;
    VECTOR axis;
} MagicDeathTrail;

#define DEATH_TRAIL ((MagicDeathTrail*)PSX_SCRATCHPAD(0x000))

void MagicProjectDeathBlade(MagicDeathTrail* trail, SVECTOR* grip, SVECTOR* tip);
void MagicProjectDeathPoints(MagicDeathTrail* trail, SVECTOR* grip, SVECTOR* tip);
void MagicDrawDeathTrail(MagicDeathTrail* trail, s32 step, s32 count);
void MagicAddDeathRibbon(MagicDeathTrail* trail, s32 color, s32 lastColor);
void MagicUpdateDeathTrail(s32 swinging);
void MagicUpdateDeathFan(s32 swinging);

// Scene state and timing
s32 g_MagicTargets;
s32 g_MagicPuffCursor;

// Positions and transforms
SVECTOR g_MagicPuffs[DEATH_PUFFS]; // pad: size
VECTOR g_MagicDeathDirection;
SVECTOR g_MagicDeathCenter;
extern VECTOR g_MagicDeathForward;

// Models, sprites and animation frames
extern SpriteRenderDesc g_MagicPuffOut;
extern SpriteRenderDesc g_MagicPuffRing;
extern SpriteRenderDesc g_MagicPuffIn;

#endif

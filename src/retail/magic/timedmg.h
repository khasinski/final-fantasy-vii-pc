#ifndef RETAIL_MAGIC_TIMEDMG_H
#define RETAIL_MAGIC_TIMEDMG_H

#include "effect.h"
#include "move_prim.h"

// Time Damage, an attack of the Tonberry.

// The slot of every part of the effect. The rings also use the turn, MagicUpdateTimeDmg and MagicFlipPage the place;
// the hands and the ripple only count frames.
typedef struct {
    s16 startFrame; // of MagicUpdateTimeDmg: the target
    s16 frame;      // of MagicFlipPage: which page is next
    SVECTOR pos;
    SVECTOR rot;
    s16 pad14[6];
} HOST_SLOT TimeDmgEffect;

// The part of the screen that ripples is a disc.
#define RINGS 16
#define SEGMENTS 16
#define SEGMENT_ANGLE (0x1000 / SEGMENTS)

// The clock appears, runs and disappears.
#define CLOCK_OPEN_FRAMES 10
#define CLOCK_RUN_FRAMES 25
#define CLOCK_CLOSE_FRAMES 10

// One cell of the screen that ripples: the projected corners and a textured quad for each display buffer.
typedef struct {
    DVECTOR* corners[4];
    POLY_FT4 prims[2];
} TimeDmgCell;

extern TimeDmgEffect g_BattleEffectSlots[];
extern s32 g_MagicCopySize;     // the diameter of the disc
extern s32 g_MagicRippleRadius; // of the disc, which also stays so far away from the edges of the screen
TimeDmgCell g_MagicCells[RINGS][SEGMENTS];
POLY_F3 g_MagicMask[2][SEGMENTS]; // black, under the disc
MagicMovePrim g_MagicScreenCopy[2];
extern MATRIX g_MagicGridMat;
extern SpriteRenderDesc g_MagicHandDesc;
extern VECTOR g_MagicHandScale0; // the long hand
extern VECTOR g_MagicHandScale1; // the short hand
DVECTOR g_MagicGridPts[RINGS + 1][SEGMENTS];
s32 g_MagicGridDepths[RINGS + 1][SEGMENTS];
DVECTOR g_MagicScreenPos;
u8 g_MagicPages[2][HOST_PACKETS(0x10000)];
s32 g_MagicTargetMask;
extern u32 g_MagicTimData[];

void MagicProjectClamped(SVECTOR* pos, DVECTOR* out);
void MagicDrawRippleMesh(s32 x, s32 y);
void MagicUpdateRippleGrid(s32 depthScale, s32 phase, s32 amp);
void MagicInitRippleMesh(void);
void MagicUpdateRipple(void);
void MagicDrawClockRing(void);
void MagicDrawClockHands(void);
void MagicUpdateTimeDmg(void);

#endif

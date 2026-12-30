#ifndef RETAIL_MAGIC_TIFA_H
#define RETAIL_MAGIC_TIFA_H

#include "tifa_effect.h"
#include "draw_model.h"
#include "geometry.h"
#include "attack_target.h"

// A trail has room for 48 points here, more than any of them uses. One effect takes three trails in a row: the middle
// and the two edges.
#define TRAIL_CAPACITY 48
#define TRAIL_COUNT 8
#include "trail.h"

// Points of a disc or a ring on the screen, at both ends of the current part.
typedef struct {
    s32 centerSxy;
    s32 curOuterSxy;
    s32 prevOuterSxy;
    u8 pad0C[0x8];
    s32 curInnerSxy;
    s32 prevInnerSxy;
} TifaFanWork;

// Colours of the discs of the sparks, behind the points that a disc uses.
typedef struct {
    u8 pad00[0x10];
    s32 center;
    s32 edge;
} TifaDiscColor;

// Colour of a trail: from `color` at the oldest point to `far` at the newest. The other two are those at both ends of
// the current segment.
typedef struct {
    ColorWord far;
    ColorWord color;
    ColorWord cur;
    ColorWord prev;
} TifaTrailColor;

typedef struct {
    s16 active;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 red; // added to the colour of the middle
    s16 size;
} TifaSpark;

typedef struct {
    SVECTOR* vertices;
    s32* model;
    OT_TYPE* ot;
    s32 otShift;
    void* prim;
    s32 flags;      // DRAW_*
    s32 tpageFlags; // the texture page of the faces in the upper half
    s32 opz;
    s32 pad20;
    s32 otz;
    s32 prevOtz;
    s32 flag;
    u32 color;
    SVECTOR center; // also a point relative to a bone
    SVECTOR point;
    SVECTOR outer;
    SVECTOR origin; // also the fourth corner of a quad
    u8 pad54[0x20];
    s32 sxy0; // of a trail: the left edge, the right edge and the middle
    s32 sxy1;
    s32 sxy2;
    u8 pad80[0x14];
    s32 prevSxy0;
    s32 prevSxy1;
    s32 prevSxy2;
    u8 padA0[0x14];
    union {
        TifaFanWork fan;
        TifaDiscColor disc;
        TifaTrailColor trail[2]; // of the edges and of the middle
    } u;
    u8 padD4[0x48];
    VECTOR direction;
} TifaDrawCtx;

#define DRAW_BOTH_SIDES 1
// From `color` to the grey of the face, else from that grey to the far colour that is set. Nothing asks for it.
#define DRAW_FADE_TO_GREY 2

#define TIFA_CTX ((TifaDrawCtx*)PSX_SCRATCHPAD(0x000))

// After the upload, g_MagicTexture holds TIFATIFA.LZS, the sparks of a hit and
// a page of primitives for each display buffer.
#define TIFA_FILE_ROOM 0x9000
#define PRIM_PAGES 0x9960
#define PRIM_PAGE_SIZE 0xB000

// Parts of a full circle in the rings and discs of light, and in the discs of the sparks
#define CIRCLE_POINTS 32
#define SPARK_POINTS 8

// Bones of Tifa
#define TIFA_BODY 1
#define TIFA_STANDING_FOOT 16
#define TIFA_KICKING_FOOT 23
#define TIFA_OTHER_HAND 28
#define TIFA_HAND 32 // the one that strikes

// How far an effect with a fadeStart has faded, up to full.
#define FADE_PROGRESS(effect, full)                                                                                    \
    ((full) / ((effect)->duration - (effect)->fadeStart) * ((effect)->frame - (effect)->fadeStart))

SVECTOR g_MagicCasterPos;
SVECTOR g_MagicTifaChargePos; // the charging fist, or where Tifa holds the target
SVECTOR g_MagicTargetHome;    // where the target stood before the attack moves it
SVECTOR g_MagicTargetHead;
SVECTOR g_MagicTargetFeet;
u8* g_MagicPrimBase; // g_MagicTexture: the pages of primitives begin PRIM_PAGES behind it
extern s32 g_MagicFlashModel[];
MagicTrail g_MagicTrails[TRAIL_COUNT];
SVECTOR g_MagicTrailPoints[TRAIL_COUNT][TRAIL_CAPACITY];
s32 g_MagicNextTrail;
TifaSpark* g_MagicSparks; // behind the room for TIFATIFA.LZS
SVECTOR g_MagicBurstPos;  // where the rays of a hit start; the middle of the drops and flashes of Dolphin Blow
SVECTOR g_MagicCircleVerts[64];
SVECTOR g_MagicOuterRing[32];
SVECTOR g_MagicInnerRing[32];

// The first writes to g_MagicCircleVerts.
void MagicBuildCircle(s32 count, s32 radius);
void MagicBuildCircleTo(s32 count, s32 radius, SVECTOR* out);
void* MagicDrawG3Model(TifaDrawCtx* ctx, s32 depthCue);
void* MagicDrawTexturedModel(TifaDrawCtx* ctx, s32 depthCue);
void MagicProjectTri(TifaDrawCtx* ctx, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2);
void MagicAddBladeSegment(TifaDrawCtx* ctx, s32 step, s32 count);
void MagicAddRibbonSegment(TifaDrawCtx* ctx, s32 step, s32 count);
void MagicPushSomersaultArc(MagicTrail* trail, SVECTOR* points, SVECTOR* to, SVECTOR* center, s32 angleStep);
void MagicPushWaterkickArc(MagicTrail* trail, SVECTOR* points, SVECTOR* to, SVECTOR* center, s32 angleStep);
void MagicSpawnFootSparkles(s32 kickingFoot);
// Both draw with the matrix that is set, a disc from g_MagicCircleVerts, a ring between the outer and the inner circle.
void MagicDrawDiscFan(TifaDrawCtx* ctx, s32 count, u32 centerColor, u32 edgeColor);
void MagicDrawRingQuad(TifaDrawCtx* ctx, s32 count, u32 outerColor, u32 innerColor);

// Effects that the attacks start
void MagicDrawHitBurstA(void);
void MagicDrawHitBurstB(void);
void MagicDrawFlash(void);
void MagicTifaFlashRing(void);
void MagicDrawShockwave(void);
void MagicTifaThrowTarget(void);
void MagicTifaCarryTarget(void);
void MagicDrawFallShell(void);
void MagicDrawImpactDome(void);
void MagicDrawImpactCrown(void);
void MagicDrawShockwaveDamped(void);
void MagicUpdateBeatRush(void);
void MagicUpdateSomersault(void);
void MagicTifaWaterkick(void);
void MagicTifaMeteodrive(void);
void MagicTifaDolphinBlow(void);
void MagicTifaMeteorStrike(void);
void MagicTifaFinalHeaven(void);

#endif

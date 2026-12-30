#ifndef RETAIL_MAGIC_EFFECT_H
#define RETAIL_MAGIC_EFFECT_H

#include <common.h>
#include <akao.h>
#include <battle/battle.h>
#include <magic/magic_private.h>
#include "effect_prims.h"
#include "work_types.h"

// Engine services and overlay buffers most effects use. Each unit still lays out its own
// g_BattleEffectSlots entry.
void* g_MagicPrimBuffer;
s32* g_MagicPageTask;    // the slot of the task that gives the page, see START_PAGE_TASK
extern u32 g_MagicTexture[]; // the pictures the effect loads into VRAM

// The entry of the task that runs, in the list for the effects or in the one that BattleDetachedRegister fills
#define CURRENT_EFFECT (&g_BattleEffectSlots[g_BattleEffectCursor])
#define CURRENT_DETACHED (&g_BattleDetachedSlots[g_BattleDetachedCursor])

// The end of the list of the scene that is drawn first: behind everything
#define OT_BACK (&g_CurrentDb->ot[0xFFF])

// The part of the screen above the menu
#define VIEW_WIDTH 320
#define VIEW_HEIGHT 166

// The primitives of an effect are written into two pages in turn. Its first task gives the page of each frame:
// MagicSelectPage takes the one of the display buffer, MagicFlipPage counts for itself in its own slot.
#define START_PAGE_TASK()                                                                                              \
    (g_MagicPageTask = (s32*)&g_BattleEffectSlots[BattleEffectRegister(MagicSelectPage)])

// Place and turn of a model
#define MODEL_POS(index) (&g_BattleModels[index].rootTrans)
#define MODEL_ROTATION(index) (&g_BattleModels[index].rootRot)
// Parts of a unit, in boneIndices: the bone that stands for each differs from model to model
#define PART_HAND 6
#define PART_OTHER_HAND 7
#define PART_MOUTH 8  // ... or what an enemy without one shoots from
#define PART_ATTACK 9 // where an attack leaves the unit
#define PART_HEAD 10
#define PART_FOOT 11
#define PART_OTHER_FOOT 12
#define FIRST_BONE(slot) g_BattleModels[slot].boneIndices[0]

typedef struct {
    s16 r;
    s16 g;
    s16 b;
} MagicRgb16;

typedef struct {
    s16 active;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14;
    s16 size;
} MagicSprayParticle;

// Saved tint/blend state of a BattleModel during a veil/fade effect.
typedef struct {
    s16 blendAlpha;
    s16 pulsePhase;
    u8 colorR;
    u8 colorG;
    u8 colorB;
    u8 pad;
} MagicSavedLook;

// A colour that is also read and set as a whole
typedef union {
    CVECTOR rgb;
    s32 word;
} ColorWord;

// Two animations. A struct, because the tasks copy the table to the stack as a whole.
typedef struct {
    SpriteAnim* anims[2];
} SpriteAnimPair;

// A piece of the trail of something that flies: where it was in one frame and in the next
typedef struct {
    s16 active;
    s16 frame;
    SVECTOR from;
    SVECTOR to;
} MagicTrailPiece;

// A target of an attack that throws many things at all of them
typedef struct {
    s32 target;
    SVECTOR pos; // pad holds the radius
    s32 shots;   // that were thrown at it
    s32 pad10;
} MagicShotTarget;

// The two ends of a blade at one moment
typedef struct {
    SVECTOR hilt;
    SVECTOR tip;
} MagicBladeEdge;

// A tile of a surface whose neighbours share their corners, with a primitive for each display buffer
typedef struct {
    SVECTOR* corners[4];
    POLY_FT4 prims[2];
} MagicTileFT4;

typedef struct {
    SVECTOR* corners[4];
    POLY_GT4 prims[2];
} MagicTileGT4;

// An entry of g_BattleEffectSlots for an effect that keeps only the two fields every effect has.
typedef struct {
    s16 startFrame;
    s16 frame;
    s16 pad04[14];
} HOST_SLOT EffectSlot;

// ... or these two and a place.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 pad0C[10];
} HOST_SLOT EffectPosSlot;

// VectorNormal takes no longer ones: they are halved until they fit.
#define TOO_LONG_TO_NORMALIZE(x) ((u32)((x) + 0x4000) > 0x8000)

#define HIT_TARGETS()                                                                                                  \
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {                                                                           \
        if ((1 << i) & g_MagicTargets) {                                                                               \
            BattleQueueTargetImpact(i);                                                                                \
        }                                                                                                              \
    }

// Counts the targets; "first" becomes the lowest of them. "isTarget" is the test for actor i: one of the two forms
// (targets >> i) & 1 and (1 << i) & targets, which the compiler does not take for the same.
#define COUNT_TARGETS(i, count, isTarget, first)                                                                       \
    for (i = 0, count = 0; i < NUM_BATTLE_ACTOR; i++) {                                                                \
        if (isTarget) {                                                                                                \
            if (++count == 1) {                                                                                        \
                first = i;                                                                                             \
            }                                                                                                          \
        }                                                                                                              \
    }

// The largest collision radius of a target or the caster that an effect grows with, and the one for the narrower
// things (2/3).
#define MAX_UNIT_RADIUS 1900
#define MAX_UNIT_RADIUS_SMALL 1266

// Things that come at so many a frame, in 1/256 pieces. Of a rate that is not whole the fraction makes one more in
// some of the frames. The loop behind it starts a piece for each ONE_PIECE in the rate.
#define ONE_PIECE 0x100
#define WITH_FRACTION(rate, frame) ((((frame) * (rate)) & (ONE_PIECE - 1)) + (rate))
#define ADD_FRACTION(rate, frame) ((rate) += ((rate) * (frame)) & (ONE_PIECE - 1)) // the same for a variable

// For g_BattleStageHideFlags
#define STAGE_HIDE_SCENE 0x7 // the background, the ground and the other parts
#define STAGE_HIDE_BACKGROUND 0x4
#define STAGE_HIDE_RAIN 0x8

// Sentinel ending g_BattleTargetSlots
#define TARGET_LIST_END 0xFF

// Bit 15 of SpriteRenderDesc.frameIndex: clutBias is added to the palette of each quad, else it is ignored.
#define SPRITE_CLUT_BIAS 0x8000

// For BattleAddDrawModePrim. What is added to a list first is drawn last: the mode for the prims is added after them,
// the one that is added before them restores what the next ones expect.
#define BLEND_ADD 0x20
#define BLEND_SUBTRACT 0x40

// A model that is drawn at once is described in the scratchpad, and many effects make a matrix there.
#define SCRATCH_MODEL ((ModelRenderDesc*)PSX_SCRATCHPAD(0x000))
#define SCRATCH_MATRIX ((MATRIX*)PSX_SCRATCHPAD(0x000))
#define SCRATCH_SCALE ((VECTOR*)PSX_SCRATCHPAD(0x020)) // behind the matrix

// A model is the size of its vertices in bytes, the vertices and then its faces. It stays an array of words: the faces
// begin where the size says, and what follows them differs, so a struct could only describe the head.
#define MODEL_VERTICES(model) ((SVECTOR*)((model) + 1))
#define MODEL_VERTEX_COUNT(model) (*(model) / 8)

// MagicStart, MagicCardResolve and the callbacks for each target always get (targets or target, caster), also where
// a function needs only one of them.
void BattleStartStageFade(s32 level, s32 frames);
void BattlePlaySoundAtActor(); // called without a prototype
void BattleMatrixFromDirection(SVECTOR* direction, MATRIX* m);
void BattleMatrixBillboardY(MATRIX* m);
OT_TYPE* BattleAddScreenFlash(); // called without a prototype
void MagicFlipPage(void);
void MagicSelectPage(void);
void MagicDrawImpact(void);
void MagicDrawImpactExact(void);
s32 MagicGetRotationAxis(VECTOR* from, VECTOR* to, VECTOR* axis);
void MagicRotateAboutAxis(s32 angle, MATRIX* matrix, VECTOR* axis);

#endif

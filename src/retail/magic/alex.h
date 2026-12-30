#ifndef RETAIL_MAGIC_ALEX_H
#define RETAIL_MAGIC_ALEX_H

#include "vertex_morph.h"
#include "summon_camera.h"
#include "render_target.h"
#include "view.h"
#include "work_types.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR vel;
    s16 scale;
    s16 pad16;
} MagicParticle;

typedef struct {
    s16 state; // EFFECT_DONE ends the effect; of a piece of the ground: its model, of a beam: the eye,
               // of the fire: the frame of the sweep
    s16 frame;
    SVECTOR pos;
    SVECTOR vel;
    union {
        s32 all;
        u8 axis[4]; // in 1/256 of a turn
    } spin;
    s16 scale;
    s16 rise;
    s16 colorTo; // place in the colours of the beam
    s16 colorFrom;
} HOST_SLOT AlexEffect;

// Moves the renderer to a piece of the ground.
#define PLACE_PIECE(work)                                                                                              \
    (work)->rotation.vx = effect->spin.axis[0] * 16;                                                                   \
    (work)->rotation.vy = effect->spin.axis[1] * 16;                                                                   \
    (work)->rotation.vz = effect->spin.axis[2] * 16;                                                                   \
    RotMatrix(&(work)->rotation, &(work)->matrix);                                                                     \
    (work)->matrix.t[0] = effect->pos.vx;                                                                              \
    (work)->matrix.t[1] = effect->pos.vy;                                                                              \
    (work)->matrix.t[2] = effect->pos.vz;                                                                              \
    (work)->scale.vx = (work)->scale.vy = (work)->scale.vz = effect->scale;                                            \
    ScaleMatrix(&(work)->matrix, &(work)->scale);                                                                      \
    CompMatrix(&g_MagicView, &(work)->matrix, &(work)->matrix);                                                        \
    SetRotMatrix(&(work)->matrix);                                                                                     \
    SetTransMatrix(&(work)->matrix)

// Scratchpad of the pit: the corners of a face of the black cover under it.
typedef struct {
    SVECTOR corners[4];
    MATRIX matrix;
    s32 depthCue;
    s32 flag;
} AlexPitWork;

#define PIT_OT_BITS 8
#define PIT_POSES 10

#define ALEX_TARGET_Z 5000     // the middle of the targets in the scene
#define ALEX_START_DEPTH 20000 // under the ground, where Alexander begins to rise
#define SWEEP_FRAMES 15        // of a beam over the ground
#define CRACK_COUNT 100
#define PARTICLE_COUNT 200

typedef void (*MagicParticleTask)(MagicParticle*);

extern AlexEffect g_BattleEffectSlots[];

MATRIX g_MagicPlace; // in front of the targets, on the side of the caster, and turned to them
extern SVECTOR g_MagicPlaceAngle;
s32 g_MagicTargets;
SVECTOR g_MagicCracks[CRACK_COUNT][3];

// The pit: the ground sinks from pose to pose. It has its own ordering table and lies behind everything.
extern s32 g_MagicPitModel[];
extern SVECTOR* g_MagicPitPoses[PIT_POSES];
SVECTOR g_MagicPitDeltas[887];
extern ModelRenderDesc g_MagicPitModelDesc;
extern MATRIX g_MagicPitMatrix;
OT_TYPE g_MagicPitOt[2][1 << PIT_OT_BITS];
extern s32 g_MagicPitPage;
extern POLY_F4 g_MagicPitCover[2][4];
extern AlexPitWork* g_MagicPitWork;

MagicParticle g_MagicParticles[PARTICLE_COUNT];
MagicParticleTask g_MagicParticleTasks[PARTICLE_COUNT];
extern SpriteRenderDesc g_MagicSmokeDesc;
extern SpriteRenderDesc g_MagicSmokeDesc2;
extern SpriteAnim g_MagicSmokeAnim;
extern ModelRenderDesc g_MagicDebrisModelDesc;
extern s32* g_MagicDebrisModels[3];
extern ModelWork* g_MagicDebrisWork;

void* MagicAddHeightCuedPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer);
void MagicClearParticles(void);
MagicParticle* MagicAddParticle(MagicParticleTask task);
void MagicUpdateParticles(void);
void MagicDrawAlexSmoke(SVECTOR* pos, s32 frame, s16 scale);

// The effects in the order of the overlay.
void MagicShakeCamera(void);
void MagicDrawPit(void);
void MagicSpawnSwirlSmoke(void);
void MagicSpawnDebris(void);
s32 MagicSpawnFallingSmoke(void); // never sets its result
void MagicJoltCamera(void);
void MagicUpdateDampedSmoke(void);
s32 MagicSpawnMouthSmoke(void);
void MagicSweepBeam(void);
void MagicDrawBlastDisc(void);
void MagicSpawnSpikes(void);
void MagicDrawPillar(void);
void MagicDrawWhiteout(void);
void MagicUpdateRubble(void);
void MagicDrawCracks(void);
void MagicRaiseAlexander(void);
#define WHITEOUT_FRAMES 12
extern SpriteAnim* g_MagicWhiteoutFrames[WHITEOUT_FRAMES];
extern s32 g_AlexDebrisModel1[];
extern s32 g_AlexDebrisModel2[];
extern s32 g_AlexDebrisModel3[];

void MagicUpdateAlexander(void);

#endif

#ifndef RETAIL_MAGIC_LAMU_H
#define RETAIL_MAGIC_LAMU_H

#include "effect.h"

// Ramuh (Lamu): under lightning a rock grows out of the ground, the summon appears on its top and discharges his staff
// over the targets.
#define STAFF_BONE 45
#define GROUND_STEP_COUNT 8 // moves and rests in turn

typedef struct {
    s16 startFrame;   // of a shake: how far; of the ground: its step
    s16 frame;        // of an arc: how many are left
    SVECTOR pos;      // of an arc and a bolt: set, but not read
    SVECTOR velocity; // of an arc and a bolt: the rotation
    CVECTOR rotation;
    CVECTOR spin;
    s16 size;
    s16 pad1E;
} HOST_SLOT MagicLamuEffect;

extern MagicLamuEffect g_BattleEffectSlots[];
SpriteAnim g_MagicSparkFrames;
SVECTOR* g_MagicSource; // where the lightning comes from
MATRIX g_MagicScene;
MagicLamuEffect* g_MagicShake; // the task that shakes the camera
extern SVECTOR* g_MagicGroundShapes[GROUND_STEP_COUNT / 2];
extern s16 g_MagicGroundTimes[GROUND_STEP_COUNT];
SpriteAnim g_MagicDustFrames;
SpriteAnim g_MagicFlashFrames;

void* MagicAddArc(SpriteRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);
void* MagicAddSpark(SpriteRenderDesc* desc, OT_TYPE* ot, s32 otLen, void* prim);

// Models, sprites and animation frames
extern BattleSpriteDesc g_MagicGlint;
extern SpriteRenderDesc g_MagicArc;
extern ModelRenderDesc g_MagicStone;
SpriteRenderDesc g_MagicDust;
extern ModelRenderDesc g_MagicGround;
extern SpriteRenderDesc g_MagicSpark;
extern SpriteAnim g_MagicBoltFramesA;
extern SpriteAnim g_MagicBoltFramesB;
extern SpriteRenderDesc g_MagicBolt;
extern BattleSpriteDesc g_MagicHalo;
extern SpriteRenderDesc g_MagicHit;
extern SpriteRenderDesc g_MagicFlash;

// Positions and transforms
extern VECTOR g_MagicArcScale;
MATRIX g_MagicGroundMatrix;
extern SVECTOR g_MagicSceneRotation;
extern SVECTOR g_MagicStaff;
extern MATRIX g_MagicHaloMatrix;
extern MATRIX g_MagicFlashMatrix;
extern SVECTOR g_MagicStaffTip;
SVECTOR g_MagicTargetPos[NUM_BATTLE_ACTOR];

// Camera scripts
extern s16 g_MagicCameraScript1[];
extern s16 g_MagicCameraScript2[];

// Scene state and timing
MagicLamuEffect* g_MagicTargetShake;
s32 g_MagicTargets;

#endif

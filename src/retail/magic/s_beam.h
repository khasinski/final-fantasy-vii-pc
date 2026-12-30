#ifndef RETAIL_MAGIC_S_BEAM_H
#define RETAIL_MAGIC_S_BEAM_H

#include "effect.h"

// Satellite Beam, a limit break of Barret.

// The slot of the rays, their impacts and what starts them. s_beam_lock.c says how the tasks of the sight use it.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot; // or the speed of a piece
    s16 target;
    s16 scale;     // or the turn of a piece about X
    s16 depthBias; // how far a ray is moved towards the camera, or the turn of a piece about Y
    s16 pad1A[3];
} HOST_SLOT SBeamEffect;

extern SBeamEffect g_BattleEffectSlots[];
extern ModelRenderDesc g_MagicBeamModel;
extern ModelRenderDesc g_MagicCoreModel;
extern SVECTOR g_MagicCoreRot;
extern s32 g_MagicCoreMesh0[];
extern s32 g_MagicCoreMesh1[];
extern s32 g_MagicCoreMesh2[];
extern ModelRenderDesc g_MagicRingModel;
extern MATRIX g_MagicRingMat;
extern SpriteRenderDesc g_MagicDebrisDesc;
extern ModelRenderDesc g_MagicFlashModel;
extern MATRIX g_MagicFlashMat;
extern MATRIX* g_MagicFlashWork;
extern ModelRenderDesc g_MagicSubBeamModel;
SVECTOR g_MagicTargetCenter;
s32 g_MagicTargetMask;
s32 g_MagicBeamPitch;

void MagicLockOnTargets(void);
void MagicSpawnMainImpact(void);
void MagicDrawBeamFlash(void);
void MagicDrawSubBeam(void);
void MagicSpawnSubBeams(void);
void MagicSpawnTargetBeam(s32 index, s32 arg);
void MagicDrawMainBeam(void);
void MagicDrawBeamCore(void);
void MagicSpawnBeamRings(void);
void MagicDrawBeamDebris(void);
void MagicUpdateSBeam(void);

#endif

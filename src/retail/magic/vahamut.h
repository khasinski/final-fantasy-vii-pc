#ifndef RETAIL_MAGIC_VAHAMUT_H
#define RETAIL_MAGIC_VAHAMUT_H

#include "effect.h"
#include "summon_camera.h"
#include "view.h"

// The summon Bahamut.

// The slot of the parts of the effect, all but the lines of the charge
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot;
    s16 scale;
    s16 growth;
    MATRIX* matrix; // of a halo: the place of the beam, pos.vz is how far along it
    s16 pad1C[2];
} HOST_SLOT VahamutEffect;

// A place in the scratchpad; the offset is in bytes, that of getScratchAddr() in words.
#define SCRATCH(type, offset) ((type*)(PSX_SCRATCHPAD(0x000) + (offset)))

extern VahamutEffect g_BattleEffectSlots[];
MATRIX g_MagicPlace; // of the whole scene on the battlefield
SVECTOR g_MagicMouth;

// Parts that the scene starts
void MagicSpawnClouds(void);
void MagicDrawSky(void);
void MagicDrawPillar(void);
void MagicDrawCharge(void);
void MagicSpawnChargeLines(void);
void MagicDrawBeam(void);
void MagicSpawnBlasts(void);
void MagicDrawBurstSphere(void);
void MagicDrawRing(void);
void MagicDrawGlow(void);

// Positions and transforms
VECTOR g_MagicPillarScale;
extern SVECTOR g_MagicPillarAngle;
extern MATRIX g_MagicStormMatrix;
extern MATRIX g_MagicHaloPlace;
MATRIX g_MagicBeamPlace;
extern MATRIX g_MagicBeamHeadPlace;
extern VECTOR g_MagicBeamHeadScale;
extern VECTOR g_MagicBeamScale;
extern SVECTOR g_MagicSkyAngle;

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicPillar;
extern ModelRenderDesc g_MagicStorm;
extern ModelRenderDesc g_MagicHalo;
extern ModelRenderDesc g_MagicBeamHead;
extern ModelRenderDesc g_MagicBeam;
SpriteRenderDesc* g_MagicCloud;
extern SpriteAnim g_MagicCloudFrames;
extern SpriteAnim g_MagicFirstCloudFrames;
extern ModelRenderDesc g_MagicSky;
extern ModelRenderDesc g_MagicGlow;
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicBurstSphere;
extern SpriteAnim* g_MagicBlastFrames[];
extern SpriteRenderDesc g_MagicBlast;

// Scene state and timing
extern s32 g_MagicStormFlicker;

// Drawing buffers and scratchpad pointers
extern ModelWork* g_MagicBurstSphereWork; // the rotation is not used

#endif

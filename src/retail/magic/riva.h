#ifndef RETAIL_MAGIC_RIVA_H
#define RETAIL_MAGIC_RIVA_H

#include "effect.h"
// This effect continues the packets of the battle itself.
#undef g_MagicPrimBuffer
#define g_MagicPrimBuffer g_BattlePrim
#include "view.h"

// Leviathan (Riva): a sphere of water bursts and the summon appears, a wave rises behind it and
// swallows it, and a tidal wave rolls over the targets.

// Phases of the summon, in frames. MagicUpdateRiva walks through them.
#define GATHER_LENGTH 60
#define BURST_LENGTH 15
#define APPEAR_LENGTH 20
#define TURN_LENGTH 10
#define ROAR_LENGTH 30
#define PAUSE_LENGTH 15
#define RISE_LENGTH 45
#define TIDAL_LENGTH 27
#define SPRAY_LENGTH 35

#define SPHERE_GROW_FRAMES 45
#define SPHERE_LIFETIME 65
#define SPHERE_FACE_MAX 300
#define DROPLET_LIFETIME 15
#define SPLASH_COUNT 300
#define SEA_FRONT_FRAMES 135 // until the tidal wave comes
#define SEA_LIFETIME 182
#define TIDAL_FADE_FRAME 47
#define TIDAL_LIFETIME 62
#define TIDAL_VERTEX_COUNT 480
#define TIDAL_MORPH_FRAMES 4 // between two shapes

// models refer to their vertices by byte offset
#define VERTEX_INDEX(offset) ((offset) / (s32)sizeof(SVECTOR))

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[4];
    s16 actor;
    s16 caster;
} HOST_SLOT MagicRivaEffect;

typedef struct {
    s16 startFrame; // EFFECT_DONE when the entry is free
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
} MagicSplash;

extern MagicRivaEffect g_BattleEffectSlots[];
SVECTOR g_MagicFaceOffsets[SPHERE_FACE_MAX]; // how far each face of the burst has flown
SVECTOR g_MagicFaceVelocities[SPHERE_FACE_MAX];
s32 g_MagicFaceCount;
extern s32 g_MagicSphereModel[];

void MagicSetupBurst(void);
void MagicDrawSphere(void);

// Positions and transforms
MATRIX g_MagicScene; // where the scene plays: 5000 from the targets, on the side of the caster
extern SVECTOR g_MagicSceneRotation;
extern SVECTOR* g_MagicTidalSteps;
extern SVECTOR* g_MagicTidalShapes[7];
extern s32 g_RivaTidalWaveModel[];
#undef g_MagicTidalVertices
#define g_MagicTidalVertices ((SVECTOR*)(g_RivaTidalWaveModel + 1)) // those in the model
extern MATRIX g_MagicDropletMatrix;
extern SVECTOR g_MagicDropletRotation;
extern SVECTOR g_MagicDropletOffset;
extern MATRIX g_MagicSplashMatrix;
extern MATRIX g_MagicSeaMatrix;
extern SVECTOR g_MagicWaveRotation1;
extern SVECTOR g_MagicWaveRotation2;
extern SVECTOR g_MagicWaveOrigin;
extern SVECTOR g_MagicTidalRotation;

// Scene state and timing
extern MagicSplash* g_MagicSplashes; // in the memory of the texture, like the steps
s32 g_MagicSprayFrames;       // the count at the head of the sprite's data
MagicRivaEffect* g_MagicSeaEffect;
MagicRivaEffect* g_MagicWaveEffect;
s16 g_MagicTargets;
s16 g_MagicCaster;
s16 g_MagicSummon;

// Models, sprites and animation frames
extern BattleSpriteDesc g_MagicDroplet;
extern BattleSpriteDesc g_MagicSplash;
extern ModelRenderDesc g_MagicSea;
extern ModelRenderDesc g_MagicWave;
extern ModelRenderDesc g_MagicWaveBack;
extern ModelRenderDesc g_MagicTidalWave;
SpriteRenderDesc g_MagicSpray;
BattleModel* g_MagicCasterModel;
BattleModel* g_MagicSummonModel;

// Camera scripts
extern s16 g_MagicCameraScript1[];
extern s16 g_MagicCameraScript2[];

#endif

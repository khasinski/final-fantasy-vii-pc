//! PSYQ=3.6 CC1=2.6.3
// The descriptors and settings of Super Nova. Its pictures, models and animations come in sixteen archives, SNOVA0 to
// SNOVA15 of disc 3, which the timeline loads while it runs.
#include "effect_data.h"
#include "snova.h"

s32 g_SuperNovaBackdropModel[649]; // from the disc
s16 g_MagicCameraScript[404];      // from the disc

SVECTOR g_MagicCameraRotation;
s16 g_SuperNovaDepths[3];
SuperNovaFragment* g_SuperNovaFlight;
SuperNovaStar* g_SuperNovaWork;
MATRIX g_MagicCameraMatrix;
s16 g_MagicTargets;
s16 g_MagicCaster;
s16 g_SuperNovaSkyActive;
s16 g_SuperNovaEndState;
u32* g_SuperNovaTim1_3;
u32* g_SuperNovaTim0_0;
u32* g_SuperNovaTim1_4;
u32* g_SuperNovaTim1_5;
u32* g_SuperNovaTim0_1;
u32* g_SuperNovaTim0_3;
u32* g_SuperNovaTim0_2;
u32* g_SuperNovaTim1_0;
u32* g_SuperNovaTim3_0;
u32* g_SuperNovaTim3_1;
u32* g_SuperNovaTim4_0;
u32* g_SuperNovaTim4_1;
u32* g_SuperNovaTim5_0;
u32* g_SuperNovaTim5_1;
u32* g_SuperNovaTim5_2;
u32* g_SuperNovaTim7_0;
u32* g_SuperNovaTim7_1;
u32* g_SuperNovaTim7_2;
u32* g_SuperNovaTim7_3;
u32* g_SuperNovaTim7_4;
u32* g_SuperNovaTim7_5;
u32* g_SuperNovaTim8_0;
u32* g_SuperNovaTim9_0;
u32* g_SuperNovaTim9_1;
u32* g_SuperNovaTim9_2;
u32* g_SuperNovaTim9_3;
u32* g_SuperNovaTim9_4;
u32* g_SuperNovaTim13_0;
u32* g_SuperNovaTim14_0;
u32* g_SuperNovaTim14_1;
u32* g_SuperNovaTim14_2;
u32* g_SuperNovaTim15_0;
s32* g_SuperNovaGrowthMesh;
s32* g_SuperNovaSpiralMesh;
s32* g_SuperNovaShellMesh;
s32* g_SuperNovaSecondMesh;
s32* g_SuperNovaDetailMesh;
s32* g_SuperNovaBaseMesh;
s32* g_SuperNovaFragmentMesh0;
s32* g_SuperNovaFragmentMesh1;
s32* g_SuperNovaFragmentMesh2;
s32* g_SuperNovaFragmentFlashMesh;
s32* g_SuperNovaMorphMesh;
SVECTOR* g_SuperNovaMorphSource;
SVECTOR* g_SuperNovaMorphTarget;
s32* g_SuperNovaWaveMesh;
s32* g_SuperNovaRayMesh;
s32* g_SuperNovaSceneryMesh;
s32* g_SuperNovaObjectMesh0;
s32* g_SuperNovaObjectMesh1;
s32* g_SuperNovaShapeMesh;
s32* g_SuperNovaCoverMesh;
SVECTOR* g_SuperNovaKeyframe0;
SVECTOR* g_SuperNovaKeyframe1;
SVECTOR* g_SuperNovaKeyframe2;
SVECTOR* g_SuperNovaKeyframe3;
SVECTOR* g_SuperNovaKeyframe4;
SVECTOR* g_SuperNovaKeyframe5;
SVECTOR* g_SuperNovaKeyframe6;
SVECTOR* g_SuperNovaKeyframe7;
s32* g_SuperNovaCoreMesh;
s32* g_SuperNovaOrbInnerMesh;
s32* g_SuperNovaOrbOuterMesh;
s32* g_SuperNovaImpactMesh0;
s32* g_SuperNovaImpactMesh1;
s32* g_SuperNovaImpactMesh2;
s32* g_SuperNovaImpactMesh3;
s32* g_SuperNovaBurstMesh;
s32* g_SuperNovaInnerMesh;
s32* g_SuperNovaOuterMesh;
s32* g_SuperNovaBodyMesh;
s32* g_SuperNovaDebrisMesh0;
s32* g_SuperNovaDebrisMesh1;
s32* g_SuperNovaDebrisMesh2;
s32* g_SuperNovaSpinMesh;
SpriteAnim* g_SuperNovaRisingFrames;
SpriteAnim* g_SuperNovaStreakFrames;
SpriteAnim* g_SuperNovaPulseFrames0;
SpriteAnim* g_SuperNovaGlowFrames;
SpriteAnim* g_SuperNovaPulseFrames1;
SpriteAnim* g_SuperNovaBillboardFrames0;
SpriteAnim* g_SuperNovaBillboardFrames1;
SpriteAnim* g_SuperNovaTrailFrames;
SpriteAnim* g_SuperNovaLayerFrames;
SpriteAnim* g_SuperNovaPairFrames;
SpriteAnim* g_SuperNovaParticleFrames;
s16 g_SuperNovaFlags[10];
SVECTOR g_SuperNovaSky[SKY_STARS];
s16 g_SuperNovaStarStyle[SKY_STARS];
SVECTOR* g_SuperNovaFaceOffset;
SVECTOR* g_SuperNovaFaceVelocity;
s16* g_SuperNovaFaceOrder;
s16* g_SuperNovaFaceAge;
s32* g_SuperNovaModel;
s16 g_SuperNovaFaceCount;
VECTOR g_SuperNovaStartScale;
VECTOR g_SuperNovaEndScale;
u8* g_SuperNovaPages[2];
u8* g_SuperNovaBanks[2];
_Alignas(16) u8 g_SuperNovaBuffer[0x40000]; // two banks for the archives; the first also holds the primitives

// The captions of five stages
static SPRITE_ANIM(5) s_FrontAnim = {
    SPRITE_ANIM_MARK, 5, {
        SPRITE_FRAME(SPRITE_TRANS, -64, -16, 128, 0, PAGE(1, 704, 256), PALETTE(28), 128, 127, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -64, -16, 128, 32, PAGE(1, 704, 256), PALETTE(28), 128, 127, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -64, -16, 128, 64, PAGE(1, 704, 256), PALETTE(28), 128, 127, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -64, -16, 128, 128, PAGE(1, 704, 256), PALETTE(28), 128, 127, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -64, -16, 128, 96, PAGE(1, 704, 256), PALETTE(28), 128, 127, 32, 32),
    },
};

s16 g_SuperNovaDrag = 3584;
s16 g_SuperNovaWhitePhase = 20;
s16 g_SuperNovaPulsePhase = 0;
MATRIX g_SuperNovaStarMatrix = {IDENTITY_ROTATION};
SpriteRenderDesc g_SuperNovaParticle = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_SuperNovaPulse = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim** g_SuperNovaPulseVariants[] = {&g_SuperNovaPulseFrames0, &g_SuperNovaPulseFrames1};
SVECTOR g_SuperNovaPulseRotation = {0, 0, 0};
VECTOR g_SuperNovaPulseScale = {0x1000, 0x1000, 0x1000};
SpriteRenderDesc g_SuperNovaGlow = {NULL, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_SuperNovaGlowRotation = {0, 0, 0};
VECTOR g_SuperNovaGlowScale = {0x1000, 0x1000, 0x1000};
SpriteRenderDesc g_SuperNovaStreak = {NULL, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_SuperNovaStreakRotation = {0, 0, 0};
VECTOR g_SuperNovaStreakScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_SuperNovaSpinningModel = {NULL, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaSpinRotation = {0, 0, 0};
VECTOR g_SuperNovaSpinScale = {0x3000, 0x3000, 0x7F00};
SpriteRenderDesc g_SuperNovaPair = {NULL, {128, 128, 128, SPRITE_POLY}};
VECTOR g_SuperNovaPairScale = {0x1800, 0x1800, 0x1800};
SpriteRenderDesc g_SuperNovaLayer = {NULL, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_SuperNovaLayerRotation = {0, 0, 0};
VECTOR g_SuperNovaLayerScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_SuperNovaDebris = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32** g_SuperNovaDebrisMeshes[] = {&g_SuperNovaDebrisMesh0, &g_SuperNovaDebrisMesh1, &g_SuperNovaDebrisMesh2};
ModelRenderDesc g_SuperNovaCore = {NULL, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_SuperNovaBody = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaBodyScale = {0x800, 0x800, 0x800};
SVECTOR g_SuperNovaBodyRotation = {0, 3072, 0};
ModelRenderDesc g_SuperNovaOuter = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaOuterScale = {0x400, 0x400, 0x400};
SVECTOR g_SuperNovaOuterRotation = {0, 2048, 0};
ModelRenderDesc g_SuperNovaInner = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaInnerScale = {0x400, 0x400, 0x400};
SVECTOR g_SuperNovaInnerRotation = {0, 3072, 0};
ModelRenderDesc g_SuperNovaImpact = {NULL, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32** g_SuperNovaImpactMeshes[] = {
    &g_SuperNovaImpactMesh0, &g_SuperNovaImpactMesh0, &g_SuperNovaImpactMesh1, &g_SuperNovaImpactMesh2,
    &g_SuperNovaImpactMesh2, &g_SuperNovaImpactMesh3,
};
ModelRenderDesc g_SuperNovaBurst = {NULL, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_SuperNovaWave = {NULL, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaWaveRotation = {0, 0, 0};
ModelRenderDesc g_SuperNovaOrb = {NULL, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_SuperNovaShape = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s16 g_SuperNovaKeyframeStep = 0;
SVECTOR** g_SuperNovaKeyframes[] = {
    &g_SuperNovaKeyframe0, &g_SuperNovaKeyframe1, &g_SuperNovaKeyframe2, &g_SuperNovaKeyframe3,
    &g_SuperNovaKeyframe4, &g_SuperNovaKeyframe5, &g_SuperNovaKeyframe6, &g_SuperNovaKeyframe7,
};
SVECTOR g_SuperNovaShapeRotation = {0, -1024, 0};
SVECTOR g_SuperNovaCoverRotation = {0, 2048, 0};
SpriteRenderDesc g_SuperNovaTrail = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
s32 g_SuperNovaTrailStyles[] = {0, 4, 2, 3, 4, 2, 1};
SVECTOR g_SuperNovaTrailOrigin = {0, 0, 0};
SVECTOR g_SuperNovaTrailRotation = {0, 0, 0};
VECTOR g_SuperNovaTrailScale = {0x3000, 0x3000, 0x3000};
ModelRenderDesc g_SuperNovaScenery = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaSceneryScale = {0x1000, 0x1000, 0x1000};
SVECTOR g_SuperNovaSceneryRotation = {0, 2048, -128};
ModelRenderDesc g_SuperNovaObject = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaObjectRotation = {0, 2048, 0};
s32** g_SuperNovaObjectMeshes[] = {&g_SuperNovaObjectMesh0, &g_SuperNovaObjectMesh1};
SpriteRenderDesc g_SuperNovaBillboard = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim** g_SuperNovaBillboardFrames[] = {&g_SuperNovaBillboardFrames0, &g_SuperNovaBillboardFrames1};
ModelRenderDesc g_SuperNovaFastFlare = {
    NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_SuperNovaFastFlareRotation = {0, 0, 0};
ModelRenderDesc g_SuperNovaSlowFlare = {
    NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_SuperNovaSlowFlareRotation = {0, 0, 0};
ModelRenderDesc g_SuperNovaRay = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaRayScale = {0, 0x7F00, 0x7F00};
ModelRenderDesc g_SuperNovaMorph = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaMorphRotation = {0, 2048, 0};
s16 g_SuperNovaMorphAmount = 0;
ModelRenderDesc g_SuperNovaFragmentFlash = {NULL, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_SuperNovaFragmentScale = {0x1700, 0x1700, 0x1700};
ModelRenderDesc g_SuperNovaFragment = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32** g_SuperNovaFragmentMeshes[] = {&g_SuperNovaFragmentMesh0, &g_SuperNovaFragmentMesh1, &g_SuperNovaFragmentMesh2};
VECTOR g_SuperNovaBaseScale = {0x4F00, 0x4F00, 0x4F00};
ModelRenderDesc g_SuperNovaBase = {NULL, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaBaseRotation = {0, 2048, 256};
VECTOR g_SuperNovaDetailScale = {0x6000, 0x6000, 0x6000};
ModelRenderDesc g_SuperNovaDetail = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaDetailRotation = {0, 2048, 256};
VECTOR g_SuperNovaCompositeScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_SuperNovaComposite = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaCompositeRotation = {0, 2048, 256};
SpriteRenderDesc g_SuperNovaFront = {(SpriteAnim*)&s_FrontAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_SuperNovaFrontRotation = {0, 0, 0};
VECTOR g_SuperNovaFrontScale = {0x800, 0x800, 0x800};
VECTOR g_SuperNovaShellScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_SuperNovaShell = {NULL, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaShellRotation = {0, 0, 0};
ModelRenderDesc g_SuperNovaSpiral = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 32, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaSpiralRotation = {2048, 0, 0};
ModelRenderDesc g_SuperNovaGrowth = {NULL, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaGrowthRotation = {256, 0, 0};
SpriteRenderDesc g_SuperNovaRising = {NULL, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_SuperNovaRisingRotation = {0, 0, 0};
VECTOR g_SuperNovaRisingScale = {0x1000, 0x1000, 0x1000};
SVECTOR g_SuperNovaDistantRotation = {0, 0, 0};
s16 g_SuperNovaDistantV[] = {16, 128};
s16 g_SuperNovaDistantSize[] = {64, 127};
VECTOR g_SuperNovaSkyScale = {0x6000, 0x6000, 0x6000};
ModelRenderDesc g_SuperNovaBackdrop = {g_SuperNovaBackdropModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_SuperNovaSkyRotation = {0, 0, 0};
SVECTOR g_SuperNovaInnerSortRotation = {0, 3072, 0};
SVECTOR g_SuperNovaOuterSortRotation = {0, 2048, 0};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect bushin2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/bushin2.h"

u8 g_Bushin2Page[98304];
u8 g_Bushin2Texture[151452];
extern s32 g_Bushin2RingAModel[];
extern s32 g_Bushin2RingBModel[];
extern s32 g_Bushin2BeamModel[];
extern s32 g_Bushin2RayAModel[];
extern s32 g_Bushin2RayBModel[];
extern s32 g_Bushin2StreakModel[];
extern SpriteAnim g_Bushin2TunnelAnim;
extern s32 g_Bushin2OrbModel[];
extern s32 g_Bushin2HitModel[];
extern SpriteAnim g_Bushin2DustAnim;
extern SpriteAnim g_Bushin2ImpactAnim;
extern s32 g_Bushin2UnusedModel[];
extern s32 g_Bushin2WaveAModel[];
extern s32 g_Bushin2WaveBModel[];

s16 g_MagicDone = 0;
// The second page lies over the pictures, which are in the video memory by then.
void* g_MagicPageTable[2] = {g_Bushin2Page, g_Bushin2Texture};
ModelRenderDesc g_MagicRingModelA = {
    g_Bushin2RingAModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicRingModelB = {
    g_Bushin2RingBModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicBeamModel = {
    g_Bushin2BeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicBeamScale = {0x2000, 0, 0};
// not used
SVECTOR g_MagicUnusedAngles = {0, 0, 0};
ModelRenderDesc g_MagicRayModelA = {
    g_Bushin2RayAModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicRayScaleA = {0x2000, 0x2000, 0x2000};
SVECTOR g_MagicRayRotA = {0, 0, 0};
ModelRenderDesc g_MagicRayModelB = {
    g_Bushin2RayBModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicRayScaleB = {0x2000, 0x2000, 0x2000};
SVECTOR g_MagicRayRotB = {0, 0, 0};
ModelRenderDesc g_MagicStreakModel = {
    g_Bushin2StreakModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
#ifdef RETAIL_JP
VECTOR g_MagicStreakScale = {0x100, 0x400, 0x400};
#else
VECTOR g_MagicStreakScale = {0x200, 0x400, 0x400};
#endif
s16 g_MagicTunnelLevel = 0;
SpriteRenderDesc g_MagicTunnel = {&g_Bushin2TunnelAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicOrb = {
    g_Bushin2OrbModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
s32 g_MagicOrbStep = 0;
ModelRenderDesc g_MagicHitModel = {
    g_Bushin2HitModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicDustDesc = {&g_Bushin2DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}, 0, 0};
SpriteRenderDesc g_MagicImpact = {&g_Bushin2ImpactAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
// not used
ModelRenderDesc g_MagicUnusedModel = {
    g_Bushin2UnusedModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPillarRot = {0, 0, 0};
VECTOR g_MagicPillarScale = {0, 0, 0};
s32 g_MagicPillarLevel = 128;
ModelRenderDesc g_MagicWaveModelA = {
    g_Bushin2WaveAModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicWaveRotA = {0, 0, 0};
VECTOR g_MagicWaveScaleA = {0x4000, 0x4000, 0x4000};
ModelRenderDesc g_MagicWaveModelB = {
    g_Bushin2WaveBModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicWaveRotB = {0, 0, 0};
VECTOR g_MagicWaveScaleB = {0x4000, 0x4000, 0x4000};
ModelRenderDesc g_MagicBurst = {
    g_Bushin2OrbModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicBurstFade = 0;
s16 g_MagicFlashLevel = 0;
s16 g_MagicRoundFrames[TABLE_SIZE] = {32, 37, 43, 49, 57, 63, 70, 78, 83, 89, 95, 103, 109, 116, 127, 219};
s16 g_MagicHitFrames[TABLE_SIZE] = {34, 39, 45, 54, 60, 66, 74, 80, 85, 91, 100, 106, 112, 120, 202, 219};
s16 g_MagicRingScales[TABLE_SIZE] = {
    0x1800, 0x1900, 0x1A00, 0x1B00, 0x1C00, 0x1D00, 0x1E00, 0x1F00, 0x2000, 0x2100, 0x2200, 0x2300, 0x2400, 0x2500,
    0x3000, 0,
};
s16 g_MagicRingRolls[TABLE_SIZE] = {
    0x400, 0x200, ROLL_UPRIGHT, 0x400, 0, 0x200, ROLL_UPRIGHT, 0x400, -0x200, ROLL_UPRIGHT, 0, 0x400, 0x200, -0x200, 0,
    0,
};
s16 g_MagicHitScales[TABLE_SIZE] = {
    0x2000, 0x2100, 0x2200, 0x2300, 0x2400, 0x2500, 0x2600, 0x2700, 0x2800, 0x2900, 0x2A00, 0x2B00, 0x2C00, 0x2D00,
    0x3000, 0,
};
s16 g_MagicHitDurations[TABLE_SIZE] = {3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 7, 0};
s16 g_MagicBeamCounts[TABLE_SIZE] = {0, 0, 4, 5, 6, 7, 8, 9, 10, 11, 12, 12, 12, 12, 30, 0};
s16 g_MagicWaveScales[TABLE_SIZE] = {
    0, 0, 0, 0, 0x4000, 0x6000, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0x7F00, 0,
};
// The last two are never read: the scene is hidden from the last round but one.
MagicRgb16 g_MagicStageColors[ROUND_COUNT] = {
    {32, 96, 96},
    {96, 96, 16},
    {96, 16, 96},
    {96, 64, 8},
    {32, 32, 96},
    {32, 96, 32},
    {64, 16, 32},
    {32, 64, 16},
    {32, 16, 64},
    {32, 16, 8},
    {8, 32, 16},
    {8, 16, 32},
    {16, 0, 8},
    {8, 16, 0},
    {0, 0, 0},
};
s16 g_MagicRound = 0;
s16 g_MagicHitDelay = 0;

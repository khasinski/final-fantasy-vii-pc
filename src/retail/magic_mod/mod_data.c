//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect mod, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/mod.h"

extern SpriteAnim g_ModSparkleAnim0;
extern SpriteAnim g_ModSparkleAnim1;
extern SpriteAnim g_ModSparkleAnim2;
extern s32 g_ModSkullModel[];
extern s32 g_ModSegmentModel2[];
extern s32 g_ModSegmentModel3[];
extern s32 g_ModSegmentModel4[];
extern s32 g_ModSegmentModel5[];
extern s32 g_ModSegmentModel6[];
extern s32 g_ModSegmentModel7[];
extern s32 g_ModSegmentModel8[];
extern s32 g_ModSegmentModel9[];
extern s32 g_ModSegmentModel10[];
extern s32 g_ModSegmentModel11[];
extern s32 g_ModSegmentModel12[];
extern s32 g_ModSegmentModel13[];
extern s32 g_ModSegmentModel14[];
extern s32 g_ModHeadModel1[];
extern s32 g_ModHeadModel2[];
extern s32 g_ModHeadModel3[];
extern s32 g_ModTongueModel1[];
extern s32 g_ModTongueModel2[];
extern s32 g_ModTongueModel3[];
extern s32 g_ModGlowModel[];
extern SpriteAnim g_ModStreakAnim0;
extern SpriteAnim g_ModStreakAnim1;

s16 g_MagicTrailCursor = 0;
SpriteRenderDesc g_MagicSparkle = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicSparkleAnims[3] = {&g_ModSparkleAnim0, &g_ModSparkleAnim1, &g_ModSparkleAnim2};
// not used
SVECTOR g_MagicUnusedAngles = {0, 0, 0};
ModelRenderDesc g_MagicSegment = {NULL, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
// The first one is not used: g_MagicHeadModels has it.
s32* g_MagicSegmentModels[SEGMENT_COUNT] = {
    g_ModSkullModel, g_ModSegmentModel2, g_ModSegmentModel3, g_ModSegmentModel4, g_ModSegmentModel5,
    g_ModSegmentModel6, g_ModSegmentModel7, g_ModSegmentModel8, g_ModSegmentModel9, g_ModSegmentModel10,
    g_ModSegmentModel11, g_ModSegmentModel12, g_ModSegmentModel13, g_ModSegmentModel14,
};
// The skull, a fin on each side and the lower jaw
s32* g_MagicHeadModels[4] = {g_ModSkullModel, g_ModHeadModel1, g_ModHeadModel2, g_ModHeadModel3};
s32* g_MagicTongues[3] = {g_ModTongueModel1, g_ModTongueModel2, g_ModTongueModel3};
s16 g_MagicSegmentLevel = 0;
s16 g_MagicSegmentScales[SEGMENT_COUNT] = {
    0x2800, 0x2800, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000, 0x3000,
};
ModelRenderDesc g_MagicGlow = {g_ModGlowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicGlowAngles = {0, 0, 0};
SpriteRenderDesc g_MagicStreak = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicStreakAnims[2] = {&g_ModStreakAnim0, &g_ModStreakAnim1};

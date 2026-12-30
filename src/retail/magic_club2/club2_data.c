//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect club2, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_Club2RockModel1[];
extern s32 g_Club2RockModel2[];
extern s32 g_Club2RockModel3[];
extern s32 g_Club2RockModel4[];
extern s32 g_Club2RockModel5[];
extern s32 g_Club2RockModel6[];
extern s32 g_Club2SwirlModel1[];
extern s32 g_Club2SwirlModel2[];
extern s32 g_Club2SwirlModel3[];
extern s32 g_Club2SwirlModel4[];
extern s32 g_Club2SwirlModel5[];
extern s32 g_Club2SwirlModel6[];
extern s32 g_Club2SwirlModel7[];
extern s32 g_Club2SwirlModel8[];
extern s32 g_Club2SwirlModel9[];
extern s32 g_Club2SwirlModel10[];
extern SpriteAnim g_Club2RayAnim;
extern SpriteAnim g_Club2ThinRayAnim;

static SparkAnim6 s_SparkAnim = {
#include "../magic/anim_spark_6.h"
};

s32* g_MagicRockModels[6] = {
    g_Club2RockModel1, g_Club2RockModel2, g_Club2RockModel3, g_Club2RockModel4, g_Club2RockModel5, g_Club2RockModel6,
};
s32* g_MagicSwirlModels[10] = {
    g_Club2SwirlModel1, g_Club2SwirlModel2, g_Club2SwirlModel3, g_Club2SwirlModel4, g_Club2SwirlModel5,
    g_Club2SwirlModel6, g_Club2SwirlModel7, g_Club2SwirlModel8, g_Club2SwirlModel9, g_Club2SwirlModel10,
};
VECTOR g_MagicRayForward = {0, 0x1000, 0};
VECTOR g_MagicFaceForward = {0, 0, -0x1000};
VECTOR g_MagicCardForward = {0, 0, -0x1000};
VECTOR g_MagicCardAxis = {0x1000, 0, 0};
SpriteRenderDesc g_MagicRay = {&g_Club2RayAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicThinRay = {&g_Club2ThinRayAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect erave, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/erave.h"

extern s32 g_EraveRockModel1[];
extern s32 g_EraveRockModel2[];
extern s32 g_EraveRockModel3[];
extern s32 g_EraveRockModel4[];
extern SpriteAnim g_EraveSprayAnim;
extern SpriteAnim g_EraveRayAnim;

VECTOR g_MagicRayAxis = {0, -0x1000, 0};
// not used
VECTOR g_MagicUnusedAxis = {0, 0, -0x1000};
s32* g_MagicRockModels[4] = {g_EraveRockModel1, g_EraveRockModel2, g_EraveRockModel3, g_EraveRockModel4};
SpriteRenderDesc g_MagicSpraySprite = {&g_EraveSprayAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicRaySprite = {&g_EraveRayAnim, {86, 100, 80, SPRITE_POLY_TRANS}};
s32 g_MagicMoveFrames[HIT_COUNT] = {-1, 40, 58, 74, 93};
s32 g_MagicHitFrames[HIT_COUNT] = {36, 50, 66, 89, 109};
s32 g_MagicFootDustFrames[] = {24, 40, 58, 64, 74, 93, 108, 114, 122, -1};
// The original has no end here: the next variable was compared after the last sound.
s32 g_MagicSoundFrames[] = {31, 36, 50, 66, 80, 89, 105, 109, -1};
s32 g_MagicSounds[] = {344, 109, 109, 141, 399, 152, 399, 152};

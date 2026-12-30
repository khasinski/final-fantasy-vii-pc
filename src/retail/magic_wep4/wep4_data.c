//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect wep4.
#include "../magic/effect_data.h"
#include "../magic/wep4.h"

extern s32 g_Wep4RockModel[];
extern s32 g_Wep4RockModel2[];
extern s32 g_Wep4RockModel3[];
extern SpriteAnim g_Wep4DischargeAnim;
extern SpriteAnim g_Wep4GroundDustAnim;

s32* g_MagicRockModels[ROCK_KINDS] = {g_Wep4RockModel, g_Wep4RockModel2, g_Wep4RockModel3};
SpriteRenderDesc g_MagicLeftDischarge = {&g_Wep4DischargeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicRightDischarge = {&g_Wep4DischargeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicGroundDust = {&g_Wep4GroundDustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlyingDust = {&g_Wep4GroundDustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s32 g_MagicRockSizes[ROCK_KINDS] = {400, 850, 500};
s32 g_MagicRockScales[ROCK_KINDS] = {300, 570, 240};

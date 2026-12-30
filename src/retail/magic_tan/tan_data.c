//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect tan.
#include "../magic/effect_data.h"

extern SpriteAnim g_TanImpactExactAnim;
extern SpriteAnim g_TanShotAnim;

SpriteRenderDesc g_MagicImpactExact = {&g_TanImpactExactAnim, {64, 64, 64, SPRITE_POLY}};
SpriteRenderDesc g_MagicShot = {&g_TanShotAnim, {48, 48, 48, SPRITE_POLY_TRANS}};
s16 g_MagicShotScales[6] = {0x1000, 0x1800, 0x1400, 0x1100, 0x980, 0x600};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hmoon, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_HmoonDustAnim;
extern SpriteAnim g_HmoonUnusedAnim;

SpriteRenderDesc g_MagicDust = {&g_HmoonDustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// not used
SpriteRenderDesc g_MagicUnusedSprite = {&g_HmoonUnusedAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicForward = {0, 0, -0x1000};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect night, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_NightSoulAnim;
extern SpriteAnim g_NightSwirlAnim;

VECTOR g_MagicForward = {0, 0, -0x1000};
SpriteRenderDesc g_MagicSoul = {&g_NightSoulAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicSwirl = {&g_NightSwirlAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

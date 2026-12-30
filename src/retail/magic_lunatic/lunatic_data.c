//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect lunatic, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_LunaticSwirlAnim;

SpriteRenderDesc g_MagicSwirlSprite = {&g_LunaticSwirlAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicMote = {&g_LunaticSwirlAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

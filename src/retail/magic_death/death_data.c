//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect death, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/death.h"

extern SpriteAnim g_DeathPuffAnim;

SVECTOR g_MagicDeathGrip = {0, 0, 0};
SVECTOR g_MagicDeathTip = {0, 50, -470};
VECTOR g_MagicDeathForward = {0, 0, -0x1000};
SpriteRenderDesc g_MagicPuffOut = {&g_DeathPuffAnim, {48, 48, 48, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuffRing = {&g_DeathPuffAnim, {48, 48, 48, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuffIn = {&g_DeathPuffAnim, {48, 48, 48, SPRITE_POLY_TRANS}};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect matra, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_MatraBlastAnim;

VECTOR g_MagicForward = {0, 0, -0x1000};
VECTOR g_MagicCasterForward = {0, 0, -0x1000};
// not used
VECTOR g_MagicUnusedUp = {0, -0x1000, 0};
SpriteRenderDesc g_MagicBlast = {&g_MatraBlastAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

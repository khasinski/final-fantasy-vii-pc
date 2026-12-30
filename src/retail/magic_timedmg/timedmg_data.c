//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect timedmg.
#include "../magic/effect_data.h"
#include "../magic/timedmg.h"

extern SpriteAnim g_TimedmgHandAnim;

MATRIX g_MagicRingMat = {{{0x400, 0, 0}, {0, 0x400, 0}, {0, 0, 0x400}}, {0, 0, 0}};
SpriteRenderDesc g_MagicHandDesc = {&g_TimedmgHandAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicHandScale0 = {0x400, 0x400, 0x400};
VECTOR g_MagicHandScale1 = {0x400, 0x300, 0x400};

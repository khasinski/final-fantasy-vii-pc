//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect beam, after its pictures and models.
#include "../magic/effect_data.h"

extern SpriteAnim g_BeamBallAnim;
extern SpriteAnim g_BeamBurstAnim;

VECTOR g_MagicUp = {0, -0x1000, 0};
VECTOR g_MagicForward = {-0x1000, 0, 0};
SpriteRenderDesc g_MagicSpark = {&g_BeamBallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicBurst = {&g_BeamBurstAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

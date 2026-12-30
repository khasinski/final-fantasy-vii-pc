//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect ranto.
#include "../magic/effect_data.h"
#include "../magic/ranto.h"

SpriteRenderDesc g_MagicDust = {&g_MagicDustFrames, {32, 32, 32, SPRITE_POLY_TRANS}};
s16 g_MagicRound = 0;
s16 g_MagicRoundFrames[8] = {31, 35, 41, 46, 52, 57, 63, 68};

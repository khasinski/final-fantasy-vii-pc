//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect toybox.
#include "../magic/effect_data.h"

extern SpriteAnim g_ToyboxDustAnim;

VECTOR g_MagicForward = {0, 0, -0x1000};
BattleSpriteDesc g_MagicBurst = {
    -16, -16, 0, 32, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 768, 256), getClut(112, 503),
};
SpriteRenderDesc g_MagicDust = {&g_ToyboxDustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

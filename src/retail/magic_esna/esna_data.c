//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect esna, after its pictures.
#include "../magic/effect_data.h"

BattleSpriteDesc g_MagicSparkle = {
    -48, -48, 0, 0, 95, 95, 128, 128, 128, SPRITE_POLY_TRANS, PAGE_256(1, 768, 0), PALETTE_256(0),
};
SVECTOR g_MagicDirection = {0, 0, 0};
// not used
s32 g_MagicUnusedCount = 100;

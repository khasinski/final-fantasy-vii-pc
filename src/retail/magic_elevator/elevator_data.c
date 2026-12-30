//! PSYQ=3.3 CC1=2.6.3
// The flash of the effect elevator and its settings. It has no pictures and models of its own.
#include "../magic/effect_data.h"
#include "../magic/elevator.h"

static SPRITE_ANIM(8) s_FlashAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_LOW_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 256), getClut(112, 480)),
    },
};

SVECTOR g_MagicLiftCenter = {0, 0, 1700};
SVECTOR g_MagicSplinterShape[3] = {{0, -50, 0}, {-50, 50, 0}, {50, 50, 0}};
// The clut is added to that of the animation: the palette 24 rows below, 504.
SpriteRenderDesc g_MagicFlash = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}, 0, 1536};
SVECTOR g_MagicOrigin = {0, 0, 0};
SVECTOR g_MagicSplinterAngles = {0, 0, 0};
VECTOR g_MagicSplinterScale = {0x200, 0x200, 0x200};

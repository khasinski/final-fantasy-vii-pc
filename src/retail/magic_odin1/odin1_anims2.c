//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect odin1, between its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 832, 0)

// A thin ring that widens and breaks up. Only g_MagicUnusedRipple points to it.
SPRITE_ANIM(6) g_Odin1UnusedRippleAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_FRAME(0, -16, -16, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 64, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 96, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 128, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(0, -16, -16, 160, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
    },
};

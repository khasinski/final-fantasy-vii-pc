//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect climb.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

SPRITE_ANIM_OF(6, 4) g_MagicFlashFrames = {
    SPRITE_ANIM_MARK, 6, {
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, -32, 32, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, -32, 0, 0, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, 0, 32, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 64, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, -32, 96, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, -32, 0, 64, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, 0, 96, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 0, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, -32, 32, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, -32, 0, 0, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
            SPRITE_QUAD(0, 0, 0, 32, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 64, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, 0, 96, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
            SPRITE_QUAD(0, -32, 0, 64, 96, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
            SPRITE_QUAD(0, 0, -32, 96, 64, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 128, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, -32, 160, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, -32, 0, 128, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, 0, 160, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(0, -32, -32, 192, 0, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, -32, 224, 0, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
            SPRITE_QUAD(0, -32, 0, 192, 32, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
            SPRITE_QUAD(0, 0, 0, 224, 32, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
        }},
    },
};

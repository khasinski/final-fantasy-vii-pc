//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect magend, after its pictures.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE_256(1, 768, 0)

static SPRITE_ANIM_OF(1, 4) s_DropAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE_256(0), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 0, TEXTURE_PAGE, PALETTE_256(0), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 32, TEXTURE_PAGE, PALETTE_256(0), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 32, TEXTURE_PAGE, PALETTE_256(0), 32, 31, 32, 31),
        }},
    },
};

s16 g_MagicDone = 0;
SpriteRenderDesc g_MagicDrop = {(SpriteAnim*)&s_DropAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicDropSpeed = {0, 0, 100};

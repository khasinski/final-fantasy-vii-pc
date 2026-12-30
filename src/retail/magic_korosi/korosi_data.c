//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect korosi, after its pictures.
#include "../magic/effect_data.h"
#include "../magic/puff_anim.h"

static PuffAnimFull s_PuffAnim = PUFF_ANIM_FULL(SPRITE_TRANS, PAGE(1, 832, 0), PALETTE(0));

static SPRITE_ANIM_OF(1, 8) s_SkullAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 8, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -96, 0, 0, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, 0, -96, 64, 0, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, -64, -32, 0, 64, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 64, 64, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, -64, 32, 0, 128, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 64, 128, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_TRANS, -64, 96, 0, 192, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 63, 62),
            SPRITE_QUAD(SPRITE_TRANS, 0, 96, 64, 192, PAGE_256(2, 768, 0), PALETTE_256(0), 64, 64, 63, 62),
        }},
    },
};

VECTOR g_MagicForward = {0, 0, -0x1000};
VECTOR g_MagicPuffDirections[3] = {{128, -3078, 0}, {-0x800, 0x800, 0}, {1800, 0x200, 0}};
SpriteRenderDesc g_MagicSkull = {(SpriteAnim*)&s_SkullAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_PuffAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

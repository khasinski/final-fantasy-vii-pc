//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect timedmg.
#include "../magic/effect_data.h"
#include "../magic/timedmg.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

SPRITE_ANIM_OF(1, 8) g_TimedmgHandAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 8, {
            SPRITE_QUAD(0, -32, -128, 1, 1, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 31),
            SPRITE_QUAD(0, 0, -128, 32, 1, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 31),
            SPRITE_QUAD(0, -32, -96, 1, 32, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
            SPRITE_QUAD(0, 0, -96, 32, 32, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
            SPRITE_QUAD(0, -32, -64, 1, 64, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
            SPRITE_QUAD(0, 0, -64, 32, 64, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 32),
            SPRITE_QUAD(0, -32, -32, 1, 96, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 31),
            SPRITE_QUAD(0, 0, -32, 32, 96, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 31),
        }},
    },
};

static SPRITE_ANIM(1) s_RingAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -16, 64, 0, TEXTURE_PAGE, PALETTE(1), 32, 31, 32, 31),
    },
};

s32 g_MagicCopySize = 120;
s32 g_MagicRippleRadius = 60;
MATRIX g_MagicGridMat = {{{0x4000, 0, 0}, {0, 0x4000, 0}, {0, 0, 0x4000}}, {0, 0, 0}};
SpriteRenderDesc g_MagicRingDesc = {(SpriteAnim*)&s_RingAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// not used
s32 g_MagicRingRadius = 1000;
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedRingWord = 0;

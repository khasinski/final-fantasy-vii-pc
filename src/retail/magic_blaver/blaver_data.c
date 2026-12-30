//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect blaver, after its pictures and models.
#include "../magic/effect_data.h"

// g_MagicFlashFrames is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(1) frame0;
    SPRITE_FRAME_OF(4) frame1to7[7];
    SPRITE_FRAME_OF(1) frame8to9[2];
} s_FlashAnim = {
    SPRITE_ANIM_MARK, 10,
    SPRITE_FRAME(SPRITE_TRANS, -16, -16, 16, 16, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 32, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 32, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 32, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 32, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 224, 0, PAGE(1, 832, 0), PALETTE(1), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 192, 32, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 32, PAGE(1, 832, 0), PALETTE(1), 32, 31, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 64, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 224, 64, PAGE(1, 832, 0), PALETTE(1), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 192, 96, PAGE(1, 832, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 96, PAGE(1, 832, 0), PALETTE(1), 32, 31, 32, 31),
        }},
    },
    {
        SPRITE_FRAME(SPRITE_TRANS, -16, -8, 0, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -16, -8, 32, 0, PAGE(1, 832, 0), PALETTE(1), 32, 32, 16, 16),
    },
};

// g_MagicHitFrames is its number of frames.
static SPRITE_ANIM(7) s_HitAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
    },
};

SpriteRenderDesc g_MagicFlash = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicFlashOffset = {0, 0, -400};
MATRIX g_MagicFlashMatrix = {{{0x4000, 0, 0}, {0, 0x4000, 0}, {0, 0, 0x4000}}, {0, 0, 0}};
// The other three corners of the blade are not used.
SVECTOR g_MagicUnusedOffset1 = {0, 0, 0};
SVECTOR g_MagicTipOffset = {0, 0, -800};
// not used
SVECTOR g_MagicUnusedOffset2 = {0, -500, 0};
SVECTOR g_MagicUnusedOffset3 = {0, -500, -800};
SpriteRenderDesc g_MagicHit = {(SpriteAnim*)&s_HitAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

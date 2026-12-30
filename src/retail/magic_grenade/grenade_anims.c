//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect grenade.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(3) frame0;
    SPRITE_FRAME_OF(1) frame1to2[2];
} g_GrenadeSplinterAnim = {
    SPRITE_ANIM_MARK, 3,
    {0, 3, {
        SPRITE_QUAD(0, -12, -12, 32, 0, PAGE(1, 832, 0), PALETTE(0), 8, 8, 0, 0),
        SPRITE_QUAD(0, -12, -12, 32, 0, PAGE(1, 832, 0), PALETTE(0), 8, 8, 0, 0),
        SPRITE_QUAD(0, -16, -16, 0, 0, PAGE(1, 832, 0), PALETTE(0), 32, 32, 32, 31),
    }},
    {
        SPRITE_FRAME(0, -12, -12, 32, 0, PAGE(1, 832, 0), PALETTE(0), 24, 24, 24, 24),
        SPRITE_FRAME(0, -8, -8, 56, 0, PAGE(1, 832, 0), PALETTE(0), 16, 15, 16, 16),
    },
};

// g_MagicSmokeFrames is its number of frames.
SPRITE_ANIM(8) g_GrenadeSmokeAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(64, 0, 0, 0, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_FRAME(0, -32, -32, 64, 0, PAGE(1, 768, 0), PALETTE(2), 64, 63, 64, 64),
        SPRITE_CELL(64, 0, 0, 2, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_FRAME(0, -32, -32, 64, 128, PAGE(1, 768, 0), PALETTE(2), 64, 63, 64, 64),
        SPRITE_CELL(64, 0, 0, 1, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_FRAME(0, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(2), 64, 63, 64, 64),
        SPRITE_FRAME(0, -32, -32, 0, 192, PAGE(1, 768, 0), PALETTE(2), 64, 64, 64, 61),
        SPRITE_FRAME(0, -32, -32, 64, 192, PAGE(1, 768, 0), PALETTE(2), 64, 63, 64, 61),
    },
};

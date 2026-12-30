//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect thundg2.
#include "../magic/effect_data.h"

// g_MagicBoltSparkFrames is its number of frames.
SPRITE_ANIM(7) g_Thundg2BoltSparkAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 1, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 1, PAGE(1, 960, 0), PALETTE(3)),
    },
};

SPRITE_ANIM_OF(2, 2) g_MagicScreenBoltFrames = {
    SPRITE_ANIM_MARK, 2, {
        {0, 2, {
            {SPRITE_TRANS, -127, -128, 0, 0, PAGE(1, 768, 0), PALETTE(0), 254, 255, 127, 128},
            {SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -127, -1, 0, 0, PAGE(1, 768, 0), PALETTE(0), 254, 255, 127,
                128},
        }},
        {0, 2, {
            {SPRITE_TRANS, -127, -128, 0, 128, PAGE(1, 768, 0), PALETTE(0), 254, 255, 127, 128},
            {SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -127, -1, 0, 128, PAGE(1, 768, 0), PALETTE(0), 254, 255, 127,
                128},
        }},
    },
};

SPRITE_ANIM_OF(2, 2) g_MagicScreenBoltOtherFrames = {
    SPRITE_ANIM_MARK, 2, {
        {0, 2, {
            {SPRITE_TRANS, -128, -128, 0, 0, PAGE(1, 832, 0), PALETTE(0), 254, 255, 127, 128},
            {SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -128, -1, 0, 0, PAGE(1, 832, 0), PALETTE(0), 254, 255, 127,
                128},
        }},
        {0, 2, {
            {SPRITE_TRANS, -128, -128, 0, 128, PAGE(1, 832, 0), PALETTE(0), 254, 255, 127, 128},
            {SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -128, -1, 0, 128, PAGE(1, 832, 0), PALETTE(0), 254, 255, 127,
                128},
        }},
    },
};

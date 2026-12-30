//! PSYQ=3.3 CC1=2.6.3
// The animations of the effect lamu, between its pictures and models.
#include "../magic/effect_data.h"

SPRITE_ANIM(8) g_MagicDustFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(4)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(4)),
    },
};

SPRITE_ANIM(4) g_MagicBoltFramesA = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 192, 0, PAGE(1, 896, 0), PALETTE(3), 64, 63, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 128, 0, PAGE(1, 896, 0), PALETTE(3), 64, 64, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 64, 0, PAGE(1, 896, 0), PALETTE(3), 64, 64, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 0, 0, PAGE(1, 896, 0), PALETTE(3), 64, 64, 255, 255),
    },
};

SPRITE_ANIM(4) g_MagicBoltFramesB = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 192, 0, PAGE(1, 960, 0), PALETTE(5), 64, 63, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 128, 0, PAGE(1, 960, 0), PALETTE(5), 64, 64, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 64, 0, PAGE(1, 960, 0), PALETTE(5), 64, 64, 255, 255),
        SPRITE_FRAME(SPRITE_TRANS, -56, -248, 0, 0, PAGE(1, 960, 0), PALETTE(5), 64, 64, 255, 255),
    },
};

struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(1) frame0;
    SPRITE_FRAME_OF(2) frame1;
    SPRITE_FRAME_OF(3) frame2;
    SPRITE_FRAME_OF(4) frame3to7[5];
    SPRITE_FRAME_OF(3) frame8;
    SPRITE_FRAME_OF(2) frame9;
    SPRITE_FRAME_OF(1) frame10;
} g_MagicSparkFrames = {
    SPRITE_ANIM_MARK, 11,
    SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 0, 128, PAGE(1, 768, 0), PALETTE(1), 64, 64, 64,
        64),
    {0, 2, {
        SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 64, 128, PAGE(1, 768, 0), PALETTE(1), 64, 64,
            64, 64),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 0, 128,
            PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 64),
    }},
    {0, 3, {
        SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 128, 128, PAGE(1, 768, 0), PALETTE(1), 64, 64,
            64, 64),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 64, 128,
            PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 64),
        SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -12, -52, 0, 128, PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 64),
    }},
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 192, 128, PAGE(1, 768, 0), PALETTE(1), 64,
                63, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 128, 128,
                PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 64, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, -48, -12, 0, 128, PAGE(1, 768, 0), PALETTE(1), 64, 64, 64,
                64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 0, 192, PAGE(1, 768, 0), PALETTE(1), 64, 64,
                64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 192, 128,
                PAGE(1, 768, 0), PALETTE(1), 64, 63, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 128, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 64, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 64, 192, PAGE(1, 768, 0), PALETTE(1), 64,
                64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 0, 192,
                PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 192, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 63, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 128, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 128, 192, PAGE(1, 768, 0), PALETTE(1), 64,
                64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 64, 192,
                PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 0, 192, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 192, 128, PAGE(1, 768, 0),
                PALETTE(1), 64, 63, 64, 64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 128, 192,
                PAGE(1, 768, 0), PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 64, 192, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(32), -16, -16, 192, 192, PAGE(1, 768, 0), PALETTE(1), 64,
                63, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 0, 192, PAGE(1, 768, 0),
                PALETTE(1), 64, 64, 64, 63),
        }},
    },
    {0, 3, {
        SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 128, 192, PAGE(1, 768, 0),
            PALETTE(1), 64, 64, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -56, -48, 192, 192,
            PAGE(1, 768, 0), PALETTE(1), 64, 63, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 64, 192, PAGE(1, 768, 0),
            PALETTE(1), 64, 64, 64, 63),
    }},
    {0, 2, {
        SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS | SPRITE_PALETTE(32), -12, -52, 192, 192, PAGE(1, 768, 0),
            PALETTE(1), 64, 63, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 128, 192, PAGE(1, 768, 0),
            PALETTE(1), 64, 64, 64, 63),
    }},
    SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS | SPRITE_PALETTE(32), -48, -12, 192, 192, PAGE(1, 768, 0),
        PALETTE(1), 64, 63, 64, 63),
};

SparkAnim6 g_MagicFlashFrames = {
    SPRITE_ANIM_MARK, 6,
    SPRITE_FRAME(SPRITE_TRANS, -8, -8, 184, 136, PAGE(1, 768, 256), getClut(112, 504), 16, 16, 16, 16),
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 128, PAGE(1, 768, 256), getClut(112, 504), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 24, -24, 56, 136, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 56, 136, PAGE(1, 768, 256),
                getClut(112, 504), 8, 8, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, -1, 0, 128, PAGE(1, 768, 256),
                getClut(112, 504), 56, 56, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -24, 64, 136, PAGE(1, 768, 256), getClut(112, 504), 64, 64, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 64, 136, PAGE(1, 768, 256),
                getClut(112, 504), 64, 64, 24, 24),
            SPRITE_QUAD(SPRITE_TRANS, -8, -32, 88, 128, PAGE(1, 768, 256), getClut(112, 504), 16, 16, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -8, 23, 88, 128, PAGE(1, 768, 256),
                getClut(112, 504), 16, 16, 8, 8),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 128, PAGE(1, 768, 256), getClut(112, 504), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, -1, 128, 128, PAGE(1, 768, 256),
                getClut(112, 504), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 24, -8, 184, 152, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 184, 152, PAGE(1, 768, 256),
                getClut(112, 504), 8, 8, 8, 8),
        }},
    },
    {0, 6, {
        SPRITE_QUAD(SPRITE_TRANS, -24, -32, 200, 128, PAGE(1, 768, 256), getClut(112, 504), 56, 55, 32, 32),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 200, 128, PAGE(1, 768, 256),
            getClut(112, 504), 56, 55, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, -8, 192, 152, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, 23, 192, 128, PAGE(1, 768, 256),
            getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, -1, 192, 152, PAGE(1, 768, 256),
            getClut(112, 504), 8, 8, 8, 8),
    }},
    {0, 10, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 56, 128, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, 23, 56, 128, PAGE(1, 768, 256), getClut(112, 504),
            8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -15, -32, 64, 128, PAGE(1, 768, 256), getClut(112, 504), 16, 16, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -1, 23, 64, 128, PAGE(1, 768, 256), getClut(112, 504),
            16, 16, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, 16, -24, 80, 128, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -32, -8, 104, 128, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, 24, -8, 112, 128, PAGE(1, 768, 256), getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 112, 128, PAGE(1, 768, 256),
            getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, -1, 104, 128, PAGE(1, 768, 256),
            getClut(112, 504), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, 15, 80, 128, PAGE(1, 768, 256),
            getClut(112, 504), 8, 8, 8, 8),
    }},
};

//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect wlaser.
#include "../magic/effect_data.h"

// g_MagicBeamFrameCount is its number of frames.
static SPRITE_ANIM(8) s_BeamAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 8, 0, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 8, 32, PAGE(1, 896, 0), PALETTE(0), 64, 64, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 8, 64, PAGE(1, 896, 0), PALETTE(0), 200, 200, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 8, 96, PAGE(1, 896, 0), PALETTE(0), 248, 247, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 0, -16, 8, 128, PAGE(1, 896, 0), PALETTE(0), 248, 247, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 72, -16, 80, 160, PAGE(1, 896, 0), PALETTE(0), 176, 175, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 72, -16, 80, 192, PAGE(1, 896, 0), PALETTE(0), 176, 175, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, 72, -16, 80, 224, PAGE(1, 896, 0), PALETTE(0), 176, 175, 32, 31),
    },
};

static SPRITE_ANIM(3) s_SequenceAnim0 = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 2, 0, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SparkAnim6 s_SequenceAnim1 = {
    SPRITE_ANIM_MARK, 6,
    SPRITE_FRAME(SPRITE_TRANS, -8, -8, 184, 136, PAGE(1, 768, 256), getClut(112, 500), 16, 16, 16, 16),
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 128, PAGE(1, 768, 256), getClut(112, 500), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 24, -24, 56, 136, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 56, 136, PAGE(1, 768, 256), getClut(112,
                500), 8, 8, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, -1, 0, 128, PAGE(1, 768, 256), getClut(112,
                500), 56, 56, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -24, 64, 136, PAGE(1, 768, 256), getClut(112, 500), 64, 64, 24, 24),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 64, 136, PAGE(1, 768, 256), getClut(112,
                500), 64, 64, 24, 24),
            SPRITE_QUAD(SPRITE_TRANS, -8, -32, 88, 128, PAGE(1, 768, 256), getClut(112, 500), 16, 16, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -8, 23, 88, 128, PAGE(1, 768, 256), getClut(112,
                500), 16, 16, 8, 8),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 128, PAGE(1, 768, 256), getClut(112, 500), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, -1, 128, 128, PAGE(1, 768, 256), getClut(112,
                500), 56, 56, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 24, -8, 184, 152, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 184, 152, PAGE(1, 768, 256), getClut(112,
                500), 8, 8, 8, 8),
        }},
    },
    {0, 6, {
        SPRITE_QUAD(SPRITE_TRANS, -24, -32, 200, 128, PAGE(1, 768, 256), getClut(112, 500), 56, 55, 32, 32),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 200, 128, PAGE(1, 768, 256), getClut(112,
            500), 56, 55, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, -8, 192, 152, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, 23, 192, 128, PAGE(1, 768, 256), getClut(112,
            500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, -1, 192, 152, PAGE(1, 768, 256), getClut(112,
            500), 8, 8, 8, 8),
    }},
    {0, 10, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 56, 128, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, 23, 56, 128, PAGE(1, 768, 256), getClut(112, 500),
            8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -15, -32, 64, 128, PAGE(1, 768, 256), getClut(112, 500), 16, 16, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -1, 23, 64, 128, PAGE(1, 768, 256), getClut(112, 500),
            16, 16, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, 16, -24, 80, 128, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, -32, -8, 104, 128, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_TRANS, 24, -8, 112, 128, PAGE(1, 768, 256), getClut(112, 500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -32, -1, 112, 128, PAGE(1, 768, 256), getClut(112,
            500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 24, -1, 104, 128, PAGE(1, 768, 256), getClut(112,
            500), 8, 8, 8, 8),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, -24, 15, 80, 128, PAGE(1, 768, 256), getClut(112,
            500), 8, 8, 8, 8),
    }},
};

static SPRITE_ANIM(16) s_SequenceAnim2 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(2)),
    },
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[3] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
};
SpriteRenderDesc g_MagicBeam = {(SpriteAnim*)&s_BeamAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicBeamRotation = {0, -0x400, 0};

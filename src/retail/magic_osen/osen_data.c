//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect osen, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_OsenTunnelModel[];

// not used: six strips of the picture that MagicDrawCloud draws
static SPRITE_ANIM(6) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 16, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 32, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 48, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 64, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 80, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
        SPRITE_FRAME(SPRITE_TRANS, -64, -8, 128, 96, PAGE(2, 896, 0), PALETTE(3), 128, 127, 16, 16),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(2, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(2, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(2, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(2, 960, 0), PALETTE(2)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_BattleImpactAnim = {
#include "../magic/anim_sprite_8.h"
};

// g_MagicShotFrameCount is its number of frames.
static SPRITE_ANIM_OF(8, 4) s_ShotAnim = {
    SPRITE_ANIM_MARK, 8, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 0, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 0, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 0, 128, PAGE(1, 896, 0), PALETTE(4),
                64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 0, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 64, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 64, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 64, 128, PAGE(1, 896, 0), PALETTE(4),
                64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 64, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 128, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 128, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 128, 128, PAGE(1, 896, 0),
                PALETTE(4), 64, 64, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 128, 128, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 192, 128, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 192, 128, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64,
                64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 192, 128, PAGE(1, 896, 0),
                PALETTE(4), 64, 63, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 192, 128, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64,
                64),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 0, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 0, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 0, 192, PAGE(1, 896, 0), PALETTE(4),
                64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 0, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 64, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 64, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 64, 192, PAGE(1, 896, 0), PALETTE(4),
                64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 64, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 128, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 128, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 128, 192, PAGE(1, 896, 0),
                PALETTE(4), 64, 64, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 128, 192, PAGE(1, 896, 0), PALETTE(4), 64, 64, 64,
                63),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -64, -64, 192, 192, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 192, 192, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64,
                63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 192, 192, PAGE(1, 896, 0),
                PALETTE(4), 64, 63, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 192, 192, PAGE(1, 896, 0), PALETTE(4), 64, 63, 64,
                63),
        }},
    },
};

static SPRITE_ANIM(1) s_VeilAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -96, -96, 0, 0, PAGE(1, 832, 0), PALETTE(1), 192, 192, 192, 192),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {32, 32, 32, SPRITE_POLY}};
SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicVeil = {(SpriteAnim*)&s_VeilAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicVeilLevel = 0;
SpriteRenderDesc g_MagicShot = {(SpriteAnim*)&s_ShotAnim, {104, 104, 104, SPRITE_POLY}};
u16 g_MagicTunnelLevel = 0;
VECTOR g_MagicTunnelScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicTunnel = {g_OsenTunnelModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 0, TPAGE(0, 1, 0, 0), 0};

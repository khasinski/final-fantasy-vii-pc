//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect missile, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

extern s32 g_MissileMissileModel[];

SPRITE_ANIM(3) g_MagicFlameFrames = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(6) s_TailAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 4, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 4, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_CELL(32, SPRITE_TRANS, 2, 4, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_CELL(32, SPRITE_TRANS, 3, 4, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_CELL(32, SPRITE_TRANS, 4, 4, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 4, PAGE(1, 768, 0), PALETTE(5)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(8)),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {64, 64, 64, SPRITE_POLY}};
VECTOR g_MagicMissileScale = {0x800, 0x800, 0x800};
ModelRenderDesc g_MagicMissile = {g_MissileMissileModel, MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicFlame = {(SpriteAnim*)&g_MagicFlameFrames, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicTail = {(SpriteAnim*)&s_TailAnim, {128, 128, 128, SPRITE_POLY}};

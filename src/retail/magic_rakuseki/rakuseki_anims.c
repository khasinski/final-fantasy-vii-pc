//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect rakuseki.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/rakuseki.h"

extern s32 g_RakusekiPieceModel2[];
extern s32 g_RakusekiPieceModel3[];
extern s32 g_RakusekiPieceModel4[];
extern s32 g_RakusekiPieceModel5[];

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(1) s_ShadowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(2, 768, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(20) s_PebbleAnim = {
    SPRITE_ANIM_MARK, 20, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 6, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 7, 8, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 0, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 6, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(16, SPRITE_TRANS, 7, 9, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 0, 5, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 1, 5, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 2, 5, PAGE(1, 768, 0), PALETTE(1)),
        SPRITE_CELL(32, SPRITE_TRANS, 3, 5, PAGE(1, 768, 0), PALETTE(1)),
    },
};

SpriteRenderDesc g_MagicPebble = {(SpriteAnim*)&s_PebbleAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicPieceScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicPiece = {g_RakusekiBoulderModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicPieceModels[4] = {
    g_RakusekiPieceModel2, g_RakusekiPieceModel3, g_RakusekiPieceModel4, g_RakusekiPieceModel5,
};
SpriteRenderDesc g_MagicShadow = {(SpriteAnim*)&s_ShadowAnim, {128, 128, 128, SPRITE_POLY}};
// No code of any release reads this word, so the type is a guess.
s32 g_MagicUnusedPieceWord = 0;

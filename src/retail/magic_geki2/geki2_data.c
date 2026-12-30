//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect geki2, after its pictures and models.
#ifndef RETAIL_JP // the first release has geki2_data_jp.c
#include "../magic/effect_data.h"
#include "../magic/geki2.h"

extern s32 g_Geki2ColumnModel[];

// A mistake of the original: the 255 of the second stone should be 32, as in the first Japanese release.
static SPRITE_ANIM(6) s_StoneAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_FRAME(0, -16, -16, 64, 128, PAGE(1, 768, 0), PALETTE(2), 32, 31, 32, 32),
        SPRITE_FRAME(0, -16, -16, 96, 128, PAGE(1, 768, 0), PALETTE(2), 32, 255, 32, 32),
        SPRITE_CELL(16, 0, 4, 10, PAGE(1, 768, 0), PALETTE(2)),
        SPRITE_FRAME(0, -8, -8, 80, 160, PAGE(1, 768, 0), PALETTE(2), 16, 15, 16, 16),
        SPRITE_FRAME(0, -8, -8, 64, 176, PAGE(1, 768, 0), PALETTE(2), 16, 16, 16, 15),
        SPRITE_FRAME(0, -8, -8, 80, 176, PAGE(1, 768, 0), PALETTE(2), 16, 15, 16, 15),
    },
};

// g_MagicDustFrameCount is its number of frames.
static SPRITE_ANIM(8) s_DustAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(5)),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 64, PAGE(1, 768, 0), PALETTE(5), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(5), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 64, PAGE(1, 768, 0), PALETTE(5), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 64, PAGE(1, 768, 0), PALETTE(5), 64, 63, 64, 63),
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
#include "../magic/anim_sprite_8.h"
};

ModelRenderDesc g_MagicDome = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicDomeModels[4] = {g_Geki2DomeModel1, g_Geki2DomeModel2, g_Geki2DomeModel3, g_Geki2DomeModel4};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPuff = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicPuffOffset = {0, 0, 0};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicColumnRotation = {0, 0, 0};
ModelRenderDesc g_MagicColumn = {g_Geki2ColumnModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
VECTOR g_MagicRingScale = {0x2000, 0x2000, 0x2000};
SVECTOR g_MagicRingRotation = {0, 0, 0};
ModelRenderDesc g_MagicRing = {
    g_Geki2RingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicTubeScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicTube = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicTubeModels[4] = {g_Geki2TubeModel1, g_Geki2TubeModel2, g_Geki2TubeModel3, g_Geki2TubeModel4};
SVECTOR g_MagicTubeRotation = {0, 0, 0};
SpriteRenderDesc g_MagicStone = {(SpriteAnim*)&s_StoneAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicShockScale = {0x1000, 0x800, 0x1000};
// The clut is added to that of the faces: the column in the palette of the next row, 481.
ModelRenderDesc g_MagicShock = {g_Geki2ColumnModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 64};
SVECTOR g_MagicShockRotation = {0, 0, 0};
// The last pair is not used: there are RING_COUNT rings.
s16 g_MagicRingScales[8] = {0x800, 0x900, 0xB00, 0xE00, 0x1000, 0x1800, 0x2000, 0};
s16 g_MagicRingHeights[8] = {-3000, -2400, -1800, -1200, -600, -600, -600, 64};
#endif

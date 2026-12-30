//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect awa, after its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

extern s32 g_AwaBeamModel[];

// A dark blue bubble. The shared code that throws it up calls it a spark.
static SPRITE_ANIM(1) s_BubbleAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 3, TEXTURE_PAGE, PALETTE(0)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(12) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, TEXTURE_PAGE, PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, TEXTURE_PAGE, PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, TEXTURE_PAGE, PALETTE(1)),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicBubbleLevel = 0;
s16 g_MagicBubbleScale = 0xA00;
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_BubbleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBeamLevel = 0;
VECTOR g_MagicBeamScale = {0x1A00, 0x1000, 0x1A00};
ModelRenderDesc g_MagicBeam = {g_AwaBeamModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};

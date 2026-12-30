//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect kafun, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

extern s32 g_KafunConeModel[];

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(1) s_MistAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -120, -120, 0, 0, PAGE(1, 832, 0), PALETTE(0), 240, 240, 240, 240),
    },
};

s16 g_MagicSourcePart = PART_MOUTH;
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicMist = {(SpriteAnim*)&s_MistAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBeamLevel = 0;
VECTOR g_MagicBeamScale = {0x1A00, 0x1000, 0x1A00};
ModelRenderDesc g_MagicBeam = {g_KafunConeModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};

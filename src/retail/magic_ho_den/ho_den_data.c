//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect ho_den, after its pictures and models.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"
#include "../magic/ho_den.h"

extern s32 g_HoDenBallModel[];
extern s32 g_HoDenUnusedBoltModel1[];
extern s32 g_HoDenUnusedBoltModel2[];
extern s32 g_HoDenBoltModel1[];
extern s32 g_HoDenBoltModel2[];
extern s32 g_HoDenBoltModel3[];
extern s32 g_HoDenBoltModel4[];
extern s32 g_HoDenBoltModel5[];
extern s32 g_HoDenBoltModel6[];
extern s32 g_HoDenBoltModel7[];
extern s32 g_HoDenBoltModel8[];
extern s32 g_HoDenBoltModel9[];
extern s32 g_HoDenBoltModel10[];
extern s32 g_HoDenSparkModel1[];
extern s32 g_HoDenSparkModel2[];
extern s32 g_HoDenSparkModel3[];
extern s32 g_HoDenSparkModel4[];

static SPRITE_ANIM(2) s_FlashAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, 0, 0, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(64, 0, 1, 3, PAGE(1, 896, 0), PALETTE(0)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(0, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(0, 2, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(0, 3, PAGE(1, 960, 0), PALETTE(2)),
    },
};

SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlash = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicBall = {g_HoDenBallModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 0, TPAGE(0, 1, 0, 0), 0};
u16 g_MagicBoltLevel = 8;
VECTOR g_MagicBoltScale = {0x2000, 0x1000, 0x2000};
ModelRenderDesc g_MagicBolt = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBoltRotation = {-0x400, 0, 0};
// not used
s32* g_MagicUnusedBoltModels[2] = {g_HoDenUnusedBoltModel1, g_HoDenUnusedBoltModel2};
s32* g_MagicBoltModels[10] = {
    g_HoDenBoltModel1, g_HoDenBoltModel2, g_HoDenBoltModel3, g_HoDenBoltModel4, g_HoDenBoltModel5, g_HoDenBoltModel6,
    g_HoDenBoltModel7, g_HoDenBoltModel8, g_HoDenBoltModel9, g_HoDenBoltModel10,
};
s16 g_MagicHeadLevel = 8;
VECTOR g_MagicHeadScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicHead = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicHeadGlow = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicHeadRotation = {-0x400, 0, 0};
VECTOR g_MagicSparkScale = {0x3000, 0x3000, 0x3000};
ModelRenderDesc g_MagicSpark = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicSparkModels[4] = {g_HoDenSparkModel1, g_HoDenSparkModel2, g_HoDenSparkModel3, g_HoDenSparkModel4};

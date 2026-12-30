//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect blaster, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/blaster.h"

extern s32 g_BlasterRingModel[];
extern s32 g_BlasterSmokeRingModel[];
extern s32 g_BlasterBeamModel[];
extern s32 g_BlasterBlastGlowModel1[];
extern s32 g_BlasterBlastGlowModel2[];
extern s32 g_BlasterBlastGlowModel3[];
extern s32 g_BlasterBlastGlowModel4[];
extern s32 g_BlasterBlastGlowModel5[];
extern s32 g_BlasterBlastGlowModel6[];
extern s32 g_BlasterBlastGlowModel7[];
extern s32 g_BlasterBlastGlowModel8[];
extern s32 g_BlasterBurstModel[];

static SPRITE_ANIM(2) s_CoreLightAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 960, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(8) s_SparkAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 4, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_HALF_ROW_32(SPRITE_TRANS, 4, 5, PAGE(1, 960, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicPuffFrames[2] = {(SpriteAnim*)&s_SparkAnim, (SpriteAnim*)&s_PuffAnim};
// not used
s32 g_MagicUnusedLevel = 0;
SVECTOR g_MagicRingRotation = {0, 0, 0};
ModelRenderDesc g_MagicRing = {g_BlasterRingModel, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicCoreLevel = 0;
ModelRenderDesc g_MagicCore = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicCoreLight = {(SpriteAnim*)&s_CoreLightAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
// MagicDrawHit puts g_MagicHitModel in the place of this model.
ModelRenderDesc g_MagicHit = {
    g_BlasterSmokeRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicSmokeRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicSmoke = {
    g_BlasterSmokeRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
s16 g_MagicBeamLevel = 8;
ModelRenderDesc g_MagicBeam = {
    g_BlasterBeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicBeamRotation = {-0x400, 0, 0};
s16 g_MagicHeadLevel = 8;
VECTOR g_MagicHeadScale = {0x3000, 0x3000, 0x3000};
ModelRenderDesc g_MagicHead = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicHeadGlow = {(SpriteAnim*)&s_CoreLightAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicHeadRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBlast = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBlastGlowModels[8] = {
    g_BlasterBlastGlowModel1, g_BlasterBlastGlowModel2, g_BlasterBlastGlowModel3, g_BlasterBlastGlowModel4,
    g_BlasterBlastGlowModel5, g_BlasterBlastGlowModel6, g_BlasterBlastGlowModel7, g_BlasterBlastGlowModel8,
};
SpriteRenderDesc g_MagicBlastLight = {(SpriteAnim*)&s_CoreLightAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicBurstRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBurstModel = {
    g_BlasterBurstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};

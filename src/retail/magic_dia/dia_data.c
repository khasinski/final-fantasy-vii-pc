//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect dia, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/dia.h"

extern s32 g_DiaPulseRingModel[];
extern s32 g_DiaHaloModel[];
extern s32 g_DiaDiscModel[];
extern s32 g_DiaStreakModel[];
extern s32 g_DiaShardModel1[];
extern s32 g_DiaShardModel2[];
extern s32 g_DiaShardModel3[];
extern s32 g_DiaShardModel4[];
extern s32 g_DiaShardModel5[];
extern s32 g_DiaShardModel6[];
extern s32 g_DiaRingModel[];

static SPRITE_ANIM(10) s_MistAnim0 = {
    SPRITE_ANIM_MARK, 10, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_CELL(64, SPRITE_TRANS, 1, 2, PAGE(1, 896, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(16) s_MistAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(3)),
    },
};

SPRITE_ANIM(16) g_MagicBurstAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(0)),
    },
};

// not used
static SPRITE_ANIM(10) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 10, {
        SPRITE_CELL(64, SPRITE_TRANS, 1, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 1, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 2, 2, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 2, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(2) s_WaveGlowAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 0, PAGE(1, 768, 0), PALETTE(0), 64, 63, 64, 63),
    },
};

s16 g_MagicBlowing = 0;
ModelRenderDesc g_MagicStar = {
    g_DiaPulseRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicStarAngles = {-0x400, 0, 0};
ModelRenderDesc g_MagicHalo = {
    g_DiaHaloModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
// not used
SVECTOR g_MagicUnusedAngles = {-0x400, 0, 0};
ModelRenderDesc g_MagicRay = {
    g_DiaDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicRayAngles = {-0x400, 0, 0};
VECTOR g_MagicIcicleScale = {0x6000, 0x3000, 0x3000};
ModelRenderDesc g_MagicIcicle = {
    g_DiaStreakModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicIcicleAngles = {0x400, 0, 0};
SpriteRenderDesc g_MagicMist = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicMistFrames[2] = {(SpriteAnim*)&s_MistAnim0, (SpriteAnim*)&s_MistAnim1};
VECTOR g_MagicShardScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicShard = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicShardModels[2 * SHARD_PARTS] = {
    g_DiaShardModel1,
    g_DiaShardModel2,
    g_DiaShardModel3,
    g_DiaShardModel4,
    g_DiaShardModel5,
    g_DiaShardModel6,
};
SpriteRenderDesc g_MagicBurst = {(SpriteAnim*)&g_MagicBurstAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicRingAngles = {-0x400, 0, 0};
ModelRenderDesc g_MagicRing = {
    g_DiaRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicCone = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicConeAngles = {-0x400, 0, 0};
VECTOR g_MagicWaveScale = {0x4800, 0x4800, 0x4800};
ModelRenderDesc g_MagicWave = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicWaveGlow = {(SpriteAnim*)&s_WaveGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicWaveAngles = {-0x400, 0, 0};

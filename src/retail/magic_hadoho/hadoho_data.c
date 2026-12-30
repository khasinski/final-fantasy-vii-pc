//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect hadoho, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_HadohoShardModel1[];
extern s32 g_HadohoShardModel2[];
extern s32 g_HadohoShardModel3[];
extern s32 g_HadohoShardModel4[];
extern s32 g_HadohoBurstRingModel[];
extern s32 g_HadohoRingModel[];

static SPRITE_ANIM(2) s_GlowAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_BattleImpactAnim = {
#include "../magic/anim_battle_impact_16.h"
};

static SPRITE_ANIM(7) s_DebrisAnim = {
#include "../magic/anim_debris_7.h"
};

SPRITE_ANIM(16) g_MagicDriftFrames = {
#include "../magic/anim_drift_16.h"
};

s16 g_MagicFlareLevel = 0;
SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicShardScale = {0x1400, 0x1400, 0x1400};
ModelRenderDesc g_MagicShardModel = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicShardModels[4] = {g_HadohoShardModel1, g_HadohoShardModel2, g_HadohoShardModel3, g_HadohoShardModel4};
SVECTOR g_MagicBurstRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicBurstModel = {
    g_HadohoBurstRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicRingRotation = {-0x400, 0, 0};
ModelRenderDesc g_MagicRingModel = {
    g_HadohoRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicDrift = {(SpriteAnim*)&g_MagicDriftFrames, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicGlow = {(SpriteAnim*)&s_GlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}, 128, 0};
s16 g_MagicPlumeFade = 8;
ModelRenderDesc g_MagicPlumeModel = {
    0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPlumeRotation = {-0x400, 0, 0};
s16 g_MagicVolleyFade = 8; // what is left of the brightness
VECTOR g_MagicVolleyScale = {0x3000, 0x3000, 0x3000};
ModelRenderDesc g_MagicVolleyModel = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicVolleyGlow = {(SpriteAnim*)&s_GlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicVolleyRotation = {-0x400, 0, 0};

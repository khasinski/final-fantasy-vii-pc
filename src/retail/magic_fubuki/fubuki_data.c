//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect fubuki, after its pictures and models.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"
#include "../magic/fubuki.h"

extern s32 g_FubukiConeModel[];
extern s32 g_FubukiCrystalModel[];

static SPRITE_ANIM_OF(1, 2) s_FogAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(0, -120, -120, 0, 0, PAGE(1, 832, 0), PALETTE(1), 240, 240, 240, 240),
            SPRITE_QUAD(0, -120, -120, 0, 0, PAGE(1, 832, 0), PALETTE(1), 240, 240, 240, 240),
        }},
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_BattleImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(0)),
    },
};

SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicFog = {(SpriteAnim*)&s_FogAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicFogLevel = 0;
s16 g_MagicSnowLevel = 0;
VECTOR g_MagicConeScale = {0x1A00, 0x1000, 0x1A00};
ModelRenderDesc g_MagicCone = {g_FubukiConeModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicConeAngles = {-0x400, 0, 0};
ModelRenderDesc g_MagicCrystal = {
    g_FubukiCrystalModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};

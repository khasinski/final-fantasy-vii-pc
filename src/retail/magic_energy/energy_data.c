//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect energy, after its pictures and models. hado has the same.
#include "../magic/effect_data.h"

#ifndef MODEL // hado has models of its own
#define MODEL(name) g_Energy##name
#endif

extern s32 MODEL(BlastRingModel)[];
extern s32 MODEL(WhirlModel)[]; // g_MagicWhirlModel of the code

static SPRITE_ANIM(2) s_FlashAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, SPRITE_TRANS, 3, 0, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// g_MagicBattleImpactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_BattleImpactAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS | SPRITE_PALETTE(7), 5, PAGE(1, 640, 256), getClut(112, 487)),
    },
};

static SPRITE_ANIM(7) s_DebrisAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 2, 4, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(32, 0, 2, 5, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(32, 0, 2, 6, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 4, 14, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 5, 14, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 4, 15, PAGE(1, 768, 0), PALETTE(3)),
        SPRITE_CELL(16, 0, 5, 15, PAGE(1, 768, 0), PALETTE(3)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(6)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(6)),
    },
};

SpriteRenderDesc g_MagicBattleImpact = {(SpriteAnim*)&s_BattleImpactAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicBlastRotation = {0, 0, 0};
ModelRenderDesc g_MagicBlast = {MODEL(BlastRingModel), MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicWhirlLevel = 16;
ModelRenderDesc g_MagicWhirl = {MODEL(WhirlModel), 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicFlash = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBeamLevel = 8;
ModelRenderDesc g_MagicBeam = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBeamRotation = {-0x400, 0, 0};
s16 g_MagicHeadLevel = 8;
VECTOR g_MagicHeadScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicHead = {0, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicHeadGlow = {(SpriteAnim*)&s_FlashAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicHeadRotation = {-0x400, 0, 0};

//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect saikyo.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/saikyo.h"

extern s32 g_SaikyoBlastModel[];
extern s32 g_SaikyoBlastModel2[];
extern s32 g_SaikyoBlastModel3[];
extern s32 g_SaikyoBlastModel4[];
extern s32 g_SaikyoBlastModel5[];
extern s32 g_SaikyoBlastModel6[];
extern s32 g_SaikyoBlastModel7[];
extern s32 g_SaikyoBlastModel8[];
extern s32 g_SaikyoRockModel[];
extern s32 g_SaikyoRockModel2[];
extern s32 g_SaikyoRockModel3[];
extern s32 g_SaikyoRockModel4[];

static SPRITE_ANIM(1) s_BlastGlowAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 2, PAGE(1, 960, 0), PALETTE(4)),
    },
};

// MagicDrawWave asks for 16 frames, and BattleSpriteAnimAdd does not check: it reads on into the next animation.
// 7 and 8, its first two words, have no quads and draw nothing; 9 to 15 are the first seven puffs of s_ImpactExactAnim.
static SPRITE_ANIM(7) s_StoneAnim = {
#include "../magic/anim_stone_7.h"
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(16) s_ImpactExactAnim = {
#include "../magic/anim_impact_exact_16_2.h"
};

// Rings of seven sizes and shapes
static SPRITE_ANIM(1) s_RingAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -64, 0, 0, PAGE(1, 896, 0), PALETTE(0), 64, 64, 128, 128),
    },
};

static SPRITE_ANIM(1) s_RingAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -24, 0, 128, PAGE(1, 896, 0), PALETTE(0), 32, 32, 48, 48),
    },
};

static SPRITE_ANIM(1) s_RingAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -56, -32, 0, 192, PAGE(1, 896, 0), PALETTE(0), 112, 112, 64, 63),
    },
};

static SPRITE_ANIM(1) s_RingAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -48, -24, 56, 0, PAGE(1, 896, 0), PALETTE(0), 96, 96, 48, 48),
    },
};

static SPRITE_ANIM(1) s_RingAnim4 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -32, 32, 128, PAGE(1, 896, 0), PALETTE(0), 32, 32, 64, 64),
    },
};

static SPRITE_ANIM(1) s_RingAnim5 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -40, 64, 48, PAGE(1, 896, 0), PALETTE(0), 48, 48, 80, 80),
    },
};

static SPRITE_ANIM(1) s_RingAnim6 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -32, 112, 48, PAGE(1, 896, 0), PALETTE(0), 32, 32, 64, 64),
    },
};

SpriteRenderDesc g_MagicRing = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicRingFrames[7] = {
    (SpriteAnim*)&s_RingAnim0,
    (SpriteAnim*)&s_RingAnim1,
    (SpriteAnim*)&s_RingAnim2,
    (SpriteAnim*)&s_RingAnim3,
    (SpriteAnim*)&s_RingAnim4,
    (SpriteAnim*)&s_RingAnim5,
    (SpriteAnim*)&s_RingAnim6,
};
s16 g_MagicFlareLevel = 0;
ModelRenderDesc g_MagicBlast = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBlastModels[8] = {
    g_SaikyoBlastModel, g_SaikyoBlastModel2, g_SaikyoBlastModel3, g_SaikyoBlastModel4, g_SaikyoBlastModel5,
    g_SaikyoBlastModel6, g_SaikyoBlastModel7, g_SaikyoBlastModel8,
};
SpriteRenderDesc g_MagicBlastGlow = {(SpriteAnim*)&s_BlastGlowAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBlastLevel = 16;
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicShardModel = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicShardModels[4] = {g_SaikyoRockModel, g_SaikyoRockModel2, g_SaikyoRockModel3, g_SaikyoRockModel4};
SpriteRenderDesc g_MagicStone = {(SpriteAnim*)&s_StoneAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicWave = {
    g_MagicWaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};

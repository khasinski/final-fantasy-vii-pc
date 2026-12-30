//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect pink.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

extern s32 g_PinkBeamModel[];
extern s32 g_PinkDiscModel[];

// The "sparks" of pink_sparks.c are balls here, and bubbles in awa.
static SPRITE_ANIM(1) s_BallAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 96, 0, TEXTURE_PAGE, PALETTE(4), 64, 64, 64, 64),
    },
};

// The "drops" of pink_drop.c are glowing discs with a dark core, and hearts.
static SPRITE_ANIM(1) s_DiscAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 0, TEXTURE_PAGE, PALETTE(0), 48, 48, 48, 48),
    },
};

static SPRITE_ANIM(1) s_HeartAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 48, 0, TEXTURE_PAGE, PALETTE(3), 48, 48, 48, 48),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(12) s_ImpactAnim = {
#include "../magic/anim_sprite_12.h"
};

s16 g_MagicDone = 0;
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_BallAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicBeamLevel = 0;
VECTOR g_MagicBeamScale = {0x1A00, 0x1000, 0x1A00};
ModelRenderDesc g_MagicBeam = {g_PinkBeamModel, MODEL_SEMI_TRANS, 0, 128, PAGE(1, 0, 0), 0};
SpriteRenderDesc g_MagicDropSprite = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicDropFrames[2] = {(SpriteAnim*)&s_DiscAnim, (SpriteAnim*)&s_HeartAnim};
ModelRenderDesc g_MagicDisc = {
    g_PinkDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, PAGE(1, 0, 0), 0,
};
SVECTOR g_MagicDiscRotation = {-0x400, 0, 0};

//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect shower.
#include "../magic/effect_data.h"

extern s32 g_ShowerDiscModel[];

// g_MagicOrbFrameCount is its number of frames.
static SPRITE_ANIM(16) s_OrbAnim = {
#include "../magic/anim_orb_16.h"
};

static SPRITE_ANIM(1) s_DropAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 1, PAGE(1, 896, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(1) s_OrbitDropAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 0, 0, PAGE(1, 896, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 256), getClut(112, 504)),
    },
};

static SPRITE_ANIM(12) s_SequenceAnim1 = {
#include "../magic/anim_sprite_12.h"
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[2] = {(SpriteAnim*)&s_SequenceAnim0, (SpriteAnim*)&s_SequenceAnim1};
SpriteRenderDesc g_MagicDrop = {(SpriteAnim*)&s_DropAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicDisc = {
    g_ShowerDiscModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicDiscRotation = {-0x400, 0, 0};
SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicOrbitDrop = {(SpriteAnim*)&s_OrbitDropAnim, {128, 128, 128, SPRITE_POLY}};

//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect thunder2.
#include "../magic/effect_data.h"
#include "../magic/debris_anim.h"

extern s32 g_Thunder2FootModel[];
extern s32 g_Thunder2ShockwaveModel[];

static SPRITE_ANIM(10) s_BoltAnim = {
    SPRITE_ANIM_MARK, 10, {
        SPRITE_FRAME(0, 0, -32, 0, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 64, PAGE(1, 768, 0), PALETTE(0), 128, 128, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 128, PAGE(1, 768, 0), PALETTE(0), 248, 248, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 192, PAGE(1, 768, 0), PALETTE(0), 248, 248, 64, 63),
        SPRITE_FRAME(0, 0, -32, 0, 0, PAGE(1, 832, 0), PALETTE(0), 248, 248, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 64, PAGE(1, 832, 0), PALETTE(0), 248, 248, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 128, PAGE(1, 832, 0), PALETTE(0), 248, 248, 64, 64),
        SPRITE_FRAME(0, 0, -32, 0, 192, PAGE(1, 832, 0), PALETTE(0), 248, 248, 64, 63),
        SPRITE_FRAME(0, 0, -16, 0, 0, PAGE(1, 896, 0), PALETTE(0), 248, 248, 32, 32),
        SPRITE_FRAME(0, 0, -16, 0, 32, PAGE(1, 896, 0), PALETTE(0), 248, 248, 32, 32),
    },
};

// only for g_MagicUnusedSprite
static SPRITE_ANIM(2) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -32, 192, 192, PAGE(1, 896, 0), PALETTE(8), 32, 32, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -16, -32, 224, 192, PAGE(1, 896, 0), PALETTE(8), 32, 31, 32, 32),
    },
};

static SPRITE_ANIM(20) s_DebrisAnim = DEBRIS_ANIM(0, 0, 2, PAGE(1, 896, 0), PALETTE(1));

static SPRITE_ANIM(8) s_SequenceAnim0 = {
#include "../magic/anim_sprite_8.h"
};

static SPRITE_ANIM(8) s_SequenceAnim1 = {
#include "../magic/anim_sprite_8.h"
};

static SPRITE_ANIM(8) s_SequenceAnim2 = {
#include "../magic/anim_sprite_8_3.h"
};

static SPRITE_ANIM(8) s_SequenceAnim3 = {
#include "../magic/anim_sprite_8_4.h"
};

static SPRITE_ANIM(8) s_SpikeAnim = {
#include "../magic/anim_spike_8.h"
};

static SPRITE_ANIM(8) s_DustAnim = {
#include "../magic/anim_dust_8.h"
};

// not used: s_SequenceAnim0 once more
static SPRITE_ANIM(8) s_UnusedAnim2 = {
#include "../magic/anim_sprite_8.h"
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[4] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSpike = {(SpriteAnim*)&s_SpikeAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBolt = {(SpriteAnim*)&s_BoltAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicBoltAngles = {0, -0x400, 0};
SVECTOR g_MagicFootAngles = {0x400, -0x400, 0};
ModelRenderDesc g_MagicFoot = {g_Thunder2FootModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicShockwave = {
    g_Thunder2ShockwaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
// not used
SpriteRenderDesc g_MagicUnusedSprite = {(SpriteAnim*)&s_UnusedAnim, {128, 128, 128, SPRITE_POLY}};

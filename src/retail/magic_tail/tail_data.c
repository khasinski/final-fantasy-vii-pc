//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect tail.
#define PALETTE_ROW 483
#include "../magic/effect_data.h"
#include "../magic/tail.h"
#include "../magic/debris_anim.h"

extern s32 g_TailBeamModel[];
extern s32 g_TailFunnelModel[];
extern s32 g_TailMuzzleGlowModel[];

// g_MagicMuzzleFrames is its number of frames.
static SPRITE_ANIM(2) s_MuzzleAnim = {
    SPRITE_ANIM_MARK, 2, {
        SPRITE_CELL(32, SPRITE_TRANS, 6, 7, PAGE(1, 896, 0), PALETTE(7)),
        SPRITE_CELL(32, SPRITE_TRANS, 7, 7, PAGE(1, 896, 0), PALETTE(7)),
    },
};

static SPRITE_ANIM(20) s_DebrisAnim = DEBRIS_ANIM(0, 0, 2, PAGE(1, 896, 0), getClut(128, 481));

static SPRITE_ANIM(8) s_SequenceAnim0 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(32, SPRITE_TRANS, 4, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 6, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 7, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 4, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 5, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 6, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_TRANS, 7, 3, PAGE(1, 896, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim1 = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 4, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 5, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 6, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 7, 2, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 4, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 5, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 6, 3, PAGE(1, 896, 0), PALETTE(0)),
        SPRITE_CELL(32, SPRITE_FLIP_U | SPRITE_TRANS, 7, 3, PAGE(1, 896, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim2 = {
#include "../magic/anim_sprite_8_3.h"
};

static SPRITE_ANIM(8) s_SequenceAnim3 = {
#include "../magic/anim_sprite_8_4.h"
};

static SPRITE_ANIM(16) s_SequenceAnim4 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 832, 0), PALETTE(8)),
    },
};

static SPRITE_ANIM(8) s_SequenceAnim5 = {
#include "../magic/anim_impact_8.h"
};

static SPRITE_ANIM(8) s_SpikeAnim = {
#include "../magic/anim_spike_8.h"
};

static SPRITE_ANIM(8) s_DustAnim = {
#include "../magic/anim_dust_8.h"
};

SpriteRenderDesc g_MagicSequence = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicAnimations[6] = {
    (SpriteAnim*)&s_SequenceAnim0,
    (SpriteAnim*)&s_SequenceAnim1,
    (SpriteAnim*)&s_SequenceAnim2,
    (SpriteAnim*)&s_SequenceAnim3,
    (SpriteAnim*)&s_SequenceAnim4,
    (SpriteAnim*)&s_SequenceAnim5,
};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSpike = {(SpriteAnim*)&s_SpikeAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicBeam = {
    g_TailBeamModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicBeamScale = {0x1000, 0x1000, 0x1000};
SVECTOR g_MagicBeamAngles = {-0x400, 0, 0};
ModelRenderDesc g_MagicFunnel = {g_TailFunnelModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
#ifndef RETAIL_JP
VECTOR g_MagicFunnelScale = {0x2000, 0x2000, 0x2000};
SVECTOR g_MagicFunnelAngles = {0, 0, 0};
#else
VECTOR g_MagicFunnelScale;
SVECTOR g_MagicFunnelAngles;
#endif
SpriteRenderDesc g_MagicMuzzle = {(SpriteAnim*)&s_MuzzleAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicMuzzleGlow = {
    g_TailMuzzleGlowModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};

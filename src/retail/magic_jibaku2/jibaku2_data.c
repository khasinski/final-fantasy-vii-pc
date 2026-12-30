//! PSYQ=3.3 CC1=2.6.3
// The animations and descriptors of the effect jibaku2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/debris_anim.h"
#include "../magic/jibaku2.h"

extern s32 g_Jibaku2ShockwaveModel[];

static SPRITE_ANIM(12) s_LightningAnim0 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(12) s_LightningAnim1 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(12) s_LightningAnim2 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(12) s_LightningAnim3 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(8) s_ElectricArcAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(16) s_ExplosionAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 768, 0), PALETTE(0)),
    },
};

// Its page and palette lie outside the picture of this effect.
static SPRITE_ANIM(8) s_FlashAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_32(SPRITE_TRANS, 0, PAGE(1, 768, 256), getClut(112, 504)),
    },
};

static SPRITE_ANIM(20) s_DebrisAnim = DEBRIS_ANIM(0, 0, 4, PAGE(1, 960, 0), PALETTE(1));

static SPRITE_ANIM(8) s_SpikeAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 64, 128, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 80, 128, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 96, 128, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 112, 128, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 64, 160, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 80, 160, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 96, 160, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, -32, 112, 160, PAGE(1, 896, 0), PALETTE(4), 16, 16, 32, 32),
    },
};

static SPRITE_ANIM(8) s_SmokeAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(5)),
    },
};

SpriteRenderDesc g_MagicBurst = {NULL, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicBurstFrames[BURST_KINDS] = {
    (SpriteAnim*)&s_LightningAnim0,
    (SpriteAnim*)&s_LightningAnim1,
    (SpriteAnim*)&s_LightningAnim2,
    (SpriteAnim*)&s_LightningAnim3,
    (SpriteAnim*)&s_ElectricArcAnim,
    (SpriteAnim*)&s_ExplosionAnim,
    (SpriteAnim*)&s_FlashAnim,
};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_SmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSpike = {(SpriteAnim*)&s_SpikeAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicShockwave = {
    g_Jibaku2ShockwaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0,
};

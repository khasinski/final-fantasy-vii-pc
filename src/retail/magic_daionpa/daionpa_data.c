//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect daionpa, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_DaionpaPulseModel[];
extern s32 g_DaionpaWaveModel[];

static SPRITE_ANIM(1) s_RingAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -32, -64, 0, 0, PAGE(1, 768, 0), PALETTE(0), 64, 64, 128, 128),
    },
};

static SPRITE_ANIM(1) s_RingAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -24, 64, 0, PAGE(1, 768, 0), PALETTE(1), 32, 32, 48, 48),
    },
};

static SPRITE_ANIM(1) s_RingAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -56, -32, 144, 64, PAGE(1, 768, 0), PALETTE(2), 112, 111, 64, 64),
    },
};

static SPRITE_ANIM(1) s_RingAnim3 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -40, -16, 96, 8, PAGE(1, 768, 0), PALETTE(3), 80, 80, 32, 32),
    },
};

static SPRITE_ANIM(1) s_RingAnim4 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -32, 176, 0, PAGE(1, 768, 0), PALETTE(4), 32, 32, 64, 64),
    },
};

static SPRITE_ANIM(1) s_RingAnim5 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -24, -40, 64, 48, PAGE(1, 768, 0), PALETTE(5), 48, 48, 80, 80),
    },
};

static SPRITE_ANIM(1) s_RingAnim6 = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -24, 208, 8, PAGE(1, 768, 0), PALETTE(6), 32, 32, 48, 48),
    },
};

static SPRITE_ANIM(6) s_GlintAnim0 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(0, 2, PAGE(1, 768, 0), PALETTE(10)),
        SPRITE_CELL(64, 0, 0, 3, PAGE(1, 768, 0), PALETTE(10)),
        SPRITE_CELL(64, 0, 1, 3, PAGE(1, 768, 0), PALETTE(10)),
    },
};

static SPRITE_ANIM(6) s_GlintAnim1 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_PALETTE(1), 2, PAGE(1, 768, 0), PALETTE(11)),
        SPRITE_CELL(64, SPRITE_PALETTE(1), 0, 3, PAGE(1, 768, 0), PALETTE(11)),
        SPRITE_CELL(64, SPRITE_PALETTE(1), 1, 3, PAGE(1, 768, 0), PALETTE(11)),
    },
};

static SPRITE_ANIM(6) s_GlintAnim2 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_ROW_64(SPRITE_PALETTE(2), 2, PAGE(1, 768, 0), PALETTE(12)),
        SPRITE_CELL(64, SPRITE_PALETTE(2), 0, 3, PAGE(1, 768, 0), PALETTE(12)),
        SPRITE_CELL(64, SPRITE_PALETTE(2), 1, 3, PAGE(1, 768, 0), PALETTE(12)),
    },
};

static SPRITE_ANIM(16) s_BurstAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE(1, 832, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 1, PAGE(1, 832, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 2, PAGE(1, 832, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 3, PAGE(1, 832, 0), PALETTE(7)),
    },
};

static SPRITE_ANIM(16) s_BurstAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(1), 0, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 1, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 2, PAGE(1, 832, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 3, PAGE(1, 832, 0), PALETTE(8)),
    },
};

static SPRITE_ANIM(16) s_BurstAnim2 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(2), 0, PAGE(1, 832, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 1, PAGE(1, 832, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 2, PAGE(1, 832, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 3, PAGE(1, 832, 0), PALETTE(9)),
    },
};

SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[6] = {
    (SpriteAnim*)&s_GlintAnim0,
    (SpriteAnim*)&s_GlintAnim1,
    (SpriteAnim*)&s_GlintAnim2,
    (SpriteAnim*)&s_BurstAnim0,
    (SpriteAnim*)&s_BurstAnim1,
    (SpriteAnim*)&s_BurstAnim2,
};
ModelRenderDesc g_MagicPulseModel = {
    g_DaionpaPulseModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
s16 g_MagicWaveLevel = 0;
VECTOR g_MagicWaveScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicWave = {
    g_DaionpaWaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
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

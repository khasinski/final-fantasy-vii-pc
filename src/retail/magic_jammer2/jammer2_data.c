//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect jammer2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/jammer.h"
#include "../magic/jammer_anims.h"

extern s32 g_Jammer2PulseModel[];
extern s32 g_Jammer2WaveModel[];

static SPRITE_ANIM(16) s_PuffAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(0, 0, PAGE(1, 960, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 1, PAGE(1, 960, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 2, PAGE(1, 960, 0), PALETTE(7)),
        SPRITE_ROW_64(0, 3, PAGE(1, 960, 0), PALETTE(7)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(1), 0, PAGE(1, 960, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 1, PAGE(1, 960, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 2, PAGE(1, 960, 0), PALETTE(8)),
        SPRITE_ROW_64(SPRITE_PALETTE(1), 3, PAGE(1, 960, 0), PALETTE(8)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim2 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(2), 0, PAGE(1, 960, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 1, PAGE(1, 960, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 2, PAGE(1, 960, 0), PALETTE(9)),
        SPRITE_ROW_64(SPRITE_PALETTE(2), 3, PAGE(1, 960, 0), PALETTE(9)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim3 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(3), 0, PAGE(1, 960, 0), PALETTE(10)),
        SPRITE_ROW_64(SPRITE_PALETTE(3), 1, PAGE(1, 960, 0), PALETTE(10)),
        SPRITE_ROW_64(SPRITE_PALETTE(3), 2, PAGE(1, 960, 0), PALETTE(10)),
        SPRITE_ROW_64(SPRITE_PALETTE(3), 3, PAGE(1, 960, 0), PALETTE(10)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim4 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(4), 0, PAGE(1, 960, 0), PALETTE(11)),
        SPRITE_ROW_64(SPRITE_PALETTE(4), 1, PAGE(1, 960, 0), PALETTE(11)),
        SPRITE_ROW_64(SPRITE_PALETTE(4), 2, PAGE(1, 960, 0), PALETTE(11)),
        SPRITE_ROW_64(SPRITE_PALETTE(4), 3, PAGE(1, 960, 0), PALETTE(11)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim5 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(5), 0, PAGE(1, 960, 0), PALETTE(12)),
        SPRITE_ROW_64(SPRITE_PALETTE(5), 1, PAGE(1, 960, 0), PALETTE(12)),
        SPRITE_ROW_64(SPRITE_PALETTE(5), 2, PAGE(1, 960, 0), PALETTE(12)),
        SPRITE_ROW_64(SPRITE_PALETTE(5), 3, PAGE(1, 960, 0), PALETTE(12)),
    },
};

static SPRITE_ANIM(16) s_PuffAnim6 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_PALETTE(6), 0, PAGE(1, 960, 0), PALETTE(13)),
        SPRITE_ROW_64(SPRITE_PALETTE(6), 1, PAGE(1, 960, 0), PALETTE(13)),
        SPRITE_ROW_64(SPRITE_PALETTE(6), 2, PAGE(1, 960, 0), PALETTE(13)),
        SPRITE_ROW_64(SPRITE_PALETTE(6), 3, PAGE(1, 960, 0), PALETTE(13)),
    },
};

SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[10] = {
    (SpriteAnim*)&s_GlintAnim0,
    (SpriteAnim*)&s_GlintAnim1,
    (SpriteAnim*)&s_GlintAnim2,
    (SpriteAnim*)&s_PuffAnim0,
    (SpriteAnim*)&s_PuffAnim1,
    (SpriteAnim*)&s_PuffAnim2,
    (SpriteAnim*)&s_PuffAnim3,
    (SpriteAnim*)&s_PuffAnim4,
    (SpriteAnim*)&s_PuffAnim5,
    (SpriteAnim*)&s_PuffAnim6,
};
ModelRenderDesc g_MagicPulseModel = {
    g_Jammer2PulseModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicPulseRotation = {-0x400, 0, 0};
s16 g_MagicWaveLevel = 0;
VECTOR g_MagicWaveScale = {0x1800, 0x1800, 0x1800};
ModelRenderDesc g_MagicWave = {
    g_Jammer2WaveModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicRing = {NULL, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicRingFrames[RING_KINDS] = {
    (SpriteAnim*)&s_RingAnim0,
    (SpriteAnim*)&s_RingAnim1,
    (SpriteAnim*)&s_RingAnim2,
    (SpriteAnim*)&s_RingAnim3,
    (SpriteAnim*)&s_RingAnim4,
    (SpriteAnim*)&s_RingAnim5,
    (SpriteAnim*)&s_RingAnim6,
};

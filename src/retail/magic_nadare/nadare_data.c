//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect nadare, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/nadare.h"

extern s32 g_NadareIceModel[]; // g_MagicIceSize of the code
extern s32 g_NadareWaveModel[];

// g_MagicSnowFrames is its number of frames.
static SPRITE_ANIM(16) s_SnowAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 2, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 3, PAGE(1, 960, 0), PALETTE(2)),
    },
};

// g_MagicImpactFrameCount is its number of frames.
static SPRITE_ANIM(12) s_ImpactAnim = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(3)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(3)),
    },
};

// g_MagicIceMistFrames is its number of frames.
static SPRITE_ANIM(8) s_IceMistAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 0, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 32, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 64, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 96, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 128, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 160, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 192, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 32, 32,
            32),
        SPRITE_FRAME(SPRITE_TRANS | SPRITE_PALETTE(5), 0, 0, 224, 64, PAGE(1, 640, 256), getClut(112, 485), 32, 31, 32,
            32),
    },
};

s16 g_MagicSide = 1;
s16 g_MagicNextShard = 0;
SpriteRenderDesc g_MagicIceMist = {(SpriteAnim*)&s_IceMistAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicIceAngles = {0, 0, 0};
VECTOR g_MagicIceScale = {0x1400, 0x1400, 0x1400};
ModelRenderDesc g_MagicIce = {
    g_NadareIceModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
SpriteRenderDesc g_MagicSnow = {(SpriteAnim*)&s_SnowAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpact = {(SpriteAnim*)&s_ImpactAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicWaveScale = {0x2000, 0, 0x5000};
ModelRenderDesc g_MagicWave = {g_NadareWaveModel, MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};

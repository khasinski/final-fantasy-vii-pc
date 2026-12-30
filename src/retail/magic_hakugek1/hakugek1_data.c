//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect hakugek1, after its pictures and models.
// hakugek2 has the same.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"

#ifndef MODEL // hakugek2 has models of its own
#define MODEL(name) g_Hakugek1##name
#endif

extern s32 MODEL(ArcModel)[];

static SPRITE_ANIM(3) s_ShardAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_CELL(32, 0, 4, 1, PAGE(1, 832, 0), PALETTE(2)),
        SPRITE_FRAME(0, -12, -12, 160, 32, PAGE(1, 832, 0), PALETTE(2), 24, 24, 24, 24),
        SPRITE_FRAME(0, -8, -8, 184, 32, PAGE(1, 832, 0), PALETTE(2), 16, 16, 16, 16),
    },
};

static SPRITE_ANIM(3) s_SparkAnim = {
    SPRITE_ANIM_MARK, 3, {
        SPRITE_FRAME(0, -12, -12, 128, 0, PAGE(1, 832, 0), PALETTE(1), 24, 24, 24, 24),
        SPRITE_FRAME(0, -8, -8, 152, 0, PAGE(1, 832, 0), PALETTE(1), 16, 16, 16, 16),
        SPRITE_FRAME(0, -8, -8, 168, 0, PAGE(1, 832, 0), PALETTE(1), 16, 16, 16, 16),
    },
};

// g_MagicBlastFrames is its number of frames.
static SPRITE_ANIM(8) s_BlastAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(0, -24, -24, 8, 8, PAGE(1, 768, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -24, -24, 72, 8, PAGE(1, 768, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(0, -24, -32, 8, 128, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
        SPRITE_FRAME(0, -24, -32, 72, 128, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
        SPRITE_FRAME(0, -24, -32, 8, 64, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
        SPRITE_FRAME(0, -24, -32, 72, 64, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
        SPRITE_FRAME(0, -24, -32, 8, 192, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
        SPRITE_FRAME(0, -24, -32, 72, 192, PAGE(1, 768, 0), PALETTE(0), 40, 40, 48, 48),
    },
};

SpriteRenderDesc g_MagicBlast = {(SpriteAnim*)&s_BlastAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicShard = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicShardAnimations[3] = {
    (SpriteAnim*)&s_SparkAnim,
    (SpriteAnim*)&s_SparkAnim,
    (SpriteAnim*)&s_ShardAnim,
};
ModelRenderDesc g_MagicArc = {
    MODEL(ArcModel), MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 128, TPAGE(0, 1, 0, 0), 0,
};
ModelRenderDesc g_MagicBurst = {0, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicArcWidths[5] = {0x600, 0xA00, 0xD00, 0xF00, 0x1000};

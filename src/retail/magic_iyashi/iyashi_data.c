//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect iyashi, after its pictures and models.
#include "../magic/effect_data.h"

extern s32 g_IyashiGlowModel[];

SPRITE_ANIM(7) g_MagicSparkleFrames1 = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(64, 0, 0, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, 0, 1, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 0, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(0, -32, -32, 64, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
        SPRITE_CELL(64, 0, 2, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_CELL(64, 0, 3, 0, PAGE(1, 768, 0), PALETTE(0)),
        SPRITE_FRAME(0, -32, -32, 128, 64, PAGE(1, 768, 0), PALETTE(0), 64, 64, 64, 63),
    },
};

struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(1) frame0to1[2];
    SPRITE_FRAME_OF(2) frame2;
    SPRITE_FRAME_OF(1) frame3to7[5];
} g_MagicSparkleFrames2 = {
    SPRITE_ANIM_MARK, 8,
    {
        SPRITE_CELL(32, 0, 0, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_CELL(32, 0, 1, 0, PAGE(1, 832, 0), PALETTE(0)),
    },
    {0, 2, {
        SPRITE_QUAD(0, -16, -16, 0, 32, PAGE(1, 832, 0), PALETTE(0), 32, 32, 32, 31),
        SPRITE_QUAD(0, -16, -16, 64, 0, PAGE(1, 832, 0), PALETTE(0), 32, 32, 32, 32),
    }},
    {
        SPRITE_FRAME(0, -16, -16, 96, 0, PAGE(1, 832, 0), PALETTE(0), 32, 31, 32, 32),
        SPRITE_LOW_CELL_32(0, 0, 32, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_LOW_CELL_32(0, 1, 32, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_LOW_CELL_32(0, 2, 32, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_FRAME(0, -16, -16, 96, 32, PAGE(1, 832, 0), PALETTE(0), 32, 31, 32, 31),
    },
};

SVECTOR g_MagicHandOffset = {0, 0, -150};
ModelRenderDesc g_MagicGlow = {g_IyashiGlowModel, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicSparkle = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR g_MagicSparkleRotation = {0, 0, 0};
// not used (referenced only by unused MagicDrawShine)
BattleSpriteDesc g_MagicShine = {
    -16, -32, 0, 160, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 640, 256), getClut(112, 488),
};

//! PSYQ=3.3 CC1=2.6.3
// Animations of the effect vahamut2.
#include "../magic/effect_data.h"

extern s32 g_Vahamut2RockModel1[];
extern s32 g_Vahamut2RockModel2[];
extern s32 g_Vahamut2RockModel3[];

struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(4) frame0;
    SPRITE_FRAME_OF(2) frame1to7[7];
} g_MagicBoltAnim = {
    SPRITE_ANIM_MARK, 8,
    {0, 4, {
        SPRITE_QUAD(0, -32, -248, 0, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 0, 0),
        SPRITE_QUAD(0, -32, -248, 0, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 0, 0),
        SPRITE_QUAD(0, -32, -248, 0, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
        SPRITE_QUAD(0, -32, -120, 0, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
    }},
    {
        {0, 2, {
            SPRITE_QUAD(0, -32, -248, 64, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
            SPRITE_QUAD(0, -32, -120, 64, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(0, -32, -248, 128, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
            SPRITE_QUAD(0, -32, -120, 128, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(0, -32, -248, 192, 0, PAGE(2, 768, 0), PALETTE(0), 64, 63, 128, 128),
            SPRITE_QUAD(0, -32, -120, 192, 128, PAGE(2, 768, 0), PALETTE(0), 64, 63, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -248, 0, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -120, 0, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -248, 64, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -120, 64, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -248, 128, 0, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 128),
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -120, 128, 128, PAGE(2, 768, 0), PALETTE(0), 64, 64, 128, 126),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -248, 192, 0, PAGE(2, 768, 0), PALETTE(0), 64, 63, 128, 128),
            SPRITE_QUAD(SPRITE_FLIP_U, -32, -120, 192, 128, PAGE(2, 768, 0), PALETTE(0), 64, 63, 128, 126),
        }},
    },
};

SPRITE_ANIM(1) g_Vahamut2OrbAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_FRAME(0, -16, -16, 0, 192, PAGE(1, 768, 0), PALETTE(0), 32, 31, 32, 31),
    },
};

SPRITE_ANIM(8) g_MagicDustAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(0, 0, 0, 0, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 32, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 64, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 96, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 128, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 160, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 192, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 32, 32, 32),
        SPRITE_FRAME(0, 0, 0, 224, 160, PAGE(1, 640, 256), getClut(112, 480), 32, 31, 32, 32),
    },
};

s32* g_MagicRockModels[3] = {g_Vahamut2RockModel1, g_Vahamut2RockModel2, g_Vahamut2RockModel3};

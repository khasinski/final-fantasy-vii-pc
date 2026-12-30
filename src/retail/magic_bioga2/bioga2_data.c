//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect bioga2, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/bioga2.h"

#define TEXTURE_PAGE PAGE(1, 832, 0)

extern SVECTOR g_Bioga2SmokeVertices1[];
extern SVECTOR g_Bioga2SmokeVertices2[];
extern SVECTOR g_Bioga2SmokeVertices3[];
extern SVECTOR g_Bioga2SmokeVertices4[];
extern SVECTOR g_Bioga2SmokeVertices5[];
extern SVECTOR g_Bioga2SmokeVertices6[];
extern SVECTOR g_Bioga2SmokeVertices7[];
extern SVECTOR g_Bioga2SmokeVertices8[];
extern SVECTOR g_Bioga2SmokeVertices9[];
extern SVECTOR g_Bioga2SmokeVertices10[];
extern SVECTOR g_Bioga2SmokeVertices11[];
extern SVECTOR g_Bioga2SmokeVertices12[];
extern SVECTOR g_Bioga2SmokeVertices13[];
extern SVECTOR g_Bioga2SmokeVertices14[];
extern SVECTOR g_Bioga2SmokeVertices15[];
extern s32 g_Bioga2SmokeModel[];

SVECTOR* g_MagicSmokeShapes[SMOKE_SHAPES] = {
    g_Bioga2SmokeVertices1, g_Bioga2SmokeVertices2, g_Bioga2SmokeVertices3, g_Bioga2SmokeVertices4,
    g_Bioga2SmokeVertices5, g_Bioga2SmokeVertices6, g_Bioga2SmokeVertices7, g_Bioga2SmokeVertices8,
    g_Bioga2SmokeVertices9, g_Bioga2SmokeVertices10, g_Bioga2SmokeVertices11, g_Bioga2SmokeVertices12,
    g_Bioga2SmokeVertices13, g_Bioga2SmokeVertices14, g_Bioga2SmokeVertices15,
};

static SPRITE_ANIM(7) s_SlimeAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 0, 0, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(0, -16, -16, 48, 16, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
        SPRITE_FRAME(0, -40, -32, 96, 0, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 64),
        SPRITE_FRAME(0, -56, -32, 160, 0, TEXTURE_PAGE, PALETTE(0), 96, 95, 64, 64),
        SPRITE_FRAME(0, -56, -32, 0, 64, TEXTURE_PAGE, PALETTE(0), 112, 112, 64, 63),
        SPRITE_FRAME(0, -32, -24, 112, 64, TEXTURE_PAGE, PALETTE(0), 64, 64, 48, 48),
        SPRITE_FRAME(0, -16, -16, 192, 80, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 32),
    },
};

static SPRITE_ANIM(6) s_BubblesAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 4, TEXTURE_PAGE, PALETTE(1)),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 32, 128, TEXTURE_PAGE, PALETTE(1), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -40, -40, 80, 128, TEXTURE_PAGE, PALETTE(1), 80, 80, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -44, -44, 160, 128, TEXTURE_PAGE, PALETTE(1), 96, 95, 96, 95),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 32, 128, TEXTURE_PAGE, PALETTE(1), 48, 48, 48, 48),
        SPRITE_CELL(32, SPRITE_TRANS, 0, 4, TEXTURE_PAGE, PALETTE(1)),
    },
};

ModelRenderDesc g_MagicSmoke = {g_Bioga2SmokeModel, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
MATRIX g_MagicSmokeMatrix = {{{0x2500, 0, 0}, {0, 0x2000, 0}, {0, 0, 0x2500}}, {0, 0, 0}};
SpriteRenderDesc g_MagicSlime = {(SpriteAnim*)&s_SlimeAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBubbles = {(SpriteAnim*)&s_BubblesAnim, {128, 128, 128, SPRITE_POLY}};

//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect biora, after its pictures and models.
#define PALETTE_ROW 484
#include "../magic/effect_data.h"
#include "../magic/biora.h"

extern s32 g_BioraBlobData1[];
extern s32 g_BioraBlobData2[];
extern s32 g_BioraBlobData3[];
extern s32 g_BioraBlobData4[];
extern s32 g_BioraBlobData5[];
extern s32 g_BioraBlobData6[];
extern s32 g_BioraBlobData7[];
extern s32 g_BioraBlobData8[];

static SPRITE_ANIM(6) s_BubblesAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 32, 0, PAGE(1, 832, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -40, -40, 80, 0, PAGE(1, 832, 0), PALETTE(0), 80, 80, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -48, -48, 160, 0, PAGE(1, 832, 0), PALETTE(0), 88, 88, 88, 88),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 32, 0, PAGE(1, 832, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_CELL(32, SPRITE_TRANS, 0, 0, PAGE(1, 832, 0), PALETTE(0)),
    },
};

static SPRITE_ANIM(7) s_SlimeAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 0, 4, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_FRAME(0, -16, -32, 48, 144, PAGE(1, 896, 0), PALETTE(1), 32, 32, 32, 32),
        SPRITE_FRAME(0, -39, -64, 96, 128, PAGE(1, 896, 0), PALETTE(1), 64, 64, 64, 64),
        SPRITE_FRAME(0, -40, -80, 176, 128, PAGE(1, 896, 0), PALETTE(1), 80, 79, 64, 64),
        SPRITE_FRAME(0, -56, -96, 0, 192, PAGE(1, 896, 0), PALETTE(1), 112, 112, 64, 63),
        SPRITE_FRAME(0, -32, -112, 112, 192, PAGE(1, 896, 0), PALETTE(1), 64, 64, 48, 48),
        SPRITE_FRAME(0, -16, -112, 192, 208, PAGE(1, 896, 0), PALETTE(1), 32, 32, 32, 32),
    },
};

ModelRenderDesc g_MagicBlob = {0, MODEL_SEMI_TRANS, 0, 128, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBlobModels[BLOB_COUNT] = {
    g_BioraBlobData1, g_BioraBlobData2, g_BioraBlobData3, g_BioraBlobData4,
};
s32* g_MagicBlobShapes[BLOB_COUNT] = {
    g_BioraBlobData5, g_BioraBlobData6, g_BioraBlobData7, g_BioraBlobData8,
};
MATRIX g_MagicBlobMatrix = {IDENTITY_ROTATION, {0, 0, 0}};
SpriteRenderDesc g_MagicBubbles = {(SpriteAnim*)&s_BubblesAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSlime = {(SpriteAnim*)&s_SlimeAnim, {128, 128, 128, SPRITE_POLY}};

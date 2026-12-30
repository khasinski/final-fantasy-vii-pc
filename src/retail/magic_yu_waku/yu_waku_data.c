//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect yu_waku.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/yu_waku.h"

extern s32 g_YuWakuHeartModel[];
extern s32 g_YuWakuHeartModel2[];
extern s32 g_YuWakuHeartModel3[];
extern s32 g_YuWakuHeartModel4[];
extern s32 g_YuWakuHeartModel5[];
extern s32 g_YuWakuHeartModel6[];
extern s32 g_YuWakuHeartModel7[];

static SPRITE_ANIM(6) s_StarAnim0 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 1, PAGE(1, 960, 0), PALETTE(2)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 1, PAGE(1, 960, 0), PALETTE(2)),
    },
};

static SPRITE_ANIM(6) s_StarAnim1 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 2, PAGE(1, 960, 0), PALETTE(3)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 2, PAGE(1, 960, 0), PALETTE(3)),
    },
};

static SPRITE_ANIM(6) s_StarAnim2 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 3, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 3, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 3, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 3, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 3, PAGE(1, 960, 0), PALETTE(4)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 3, PAGE(1, 960, 0), PALETTE(4)),
    },
};

static SPRITE_ANIM(6) s_StarAnim3 = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_CELL(16, SPRITE_TRANS, 0, 4, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_CELL(16, SPRITE_TRANS, 1, 4, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_CELL(16, SPRITE_TRANS, 2, 4, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_CELL(16, SPRITE_TRANS, 3, 4, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_CELL(16, SPRITE_TRANS, 4, 4, PAGE(1, 960, 0), PALETTE(5)),
        SPRITE_CELL(16, SPRITE_TRANS, 5, 4, PAGE(1, 960, 0), PALETTE(5)),
    },
};

// g_MagicBubbleFrameCount is its number of frames.
static SPRITE_ANIM(16) s_BubbleAnim = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 0, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 48, 0, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 96, 0, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 144, 0, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 48, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 48, 48, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 96, 48, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 144, 48, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 96, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 48, 96, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 96, 96, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 144, 96, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 0, 144, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 48, 144, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 96, 144, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
        SPRITE_FRAME(SPRITE_TRANS, -24, -24, 144, 144, PAGE(1, 896, 0), PALETTE(0), 48, 48, 48, 48),
    },
};

SpriteRenderDesc g_MagicBubble = {(SpriteAnim*)&s_BubbleAnim, {64, 64, 64, SPRITE_POLY}};
SpriteRenderDesc g_MagicStar = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicStarFrames[KIND_COUNT] = {
    (SpriteAnim*)&s_StarAnim0,
    (SpriteAnim*)&s_StarAnim1,
    (SpriteAnim*)&s_StarAnim2,
    (SpriteAnim*)&s_StarAnim3,
};
SpriteRenderDesc g_MagicFallingStar = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicFallingStarFrames[KIND_COUNT] = {
    (SpriteAnim*)&s_StarAnim0,
    (SpriteAnim*)&s_StarAnim1,
    (SpriteAnim*)&s_StarAnim2,
    (SpriteAnim*)&s_StarAnim3,
};
ModelRenderDesc g_MagicHeart = {0, 0, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicHeartModels[7] = {
    g_YuWakuHeartModel, g_YuWakuHeartModel2, g_YuWakuHeartModel3, g_YuWakuHeartModel4, g_YuWakuHeartModel5,
    g_YuWakuHeartModel6, g_YuWakuHeartModel7,
};

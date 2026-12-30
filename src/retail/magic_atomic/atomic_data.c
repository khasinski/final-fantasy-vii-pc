//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect atomic, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/atomic.h"

extern s32 g_AtomicPillarModel[];
extern s32 g_AtomicBallShellModel1[];
extern s32 g_AtomicBallShellModel2[];
extern s32 g_AtomicBallShellModel3[];
extern s32 g_AtomicBallShellModel4[];
extern s32 g_AtomicBallShellModel5[];
extern s32 g_AtomicFloorModel[];

// not used: a thread of blue lightning
static SPRITE_ANIM(8) s_UnusedAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 0, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 32, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 64, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 96, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 128, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 160, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 192, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 224, 0, PAGE(1, 768, 0), PALETTE(0), 32, 31, 128, 128),
    },
};

static SPRITE_ANIM(16) s_LightningAnim0 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 0, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 16, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 32, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 48, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 64, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 80, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 96, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 112, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 128, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 144, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 160, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 176, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 192, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 208, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 224, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 136, 136),
        SPRITE_FRAME(SPRITE_TRANS, -8, -248, 224, 136, PAGE(1, 960, 0), PALETTE(3), 16, 16, 112, 112),
    },
};

static SPRITE_ANIM(16) s_LightningAnim1 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 0, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 16, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 32, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 48, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 64, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 80, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 96, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 112, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 128, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 144, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 160, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 176, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 192, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 208, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 248, 248),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 224, 0, PAGE(1, 960, 0), PALETTE(3), 16, 16, 136, 136),
        SPRITE_FRAME(SPRITE_FLIP_U | SPRITE_TRANS, -8, -248, 224, 136, PAGE(1, 960, 0), PALETTE(3), 16, 16, 112, 112),
    },
};

// not used: the upper half of s_LightAnim0
static SPRITE_ANIM_OF(1, 4) s_UnusedAnim2 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -16, -32, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 16, -32, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 8) s_LightAnim0 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 8, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 16, -32, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 16, 0, 240, 128, PAGE(1, 960, 0), PALETTE(9), 16,
                15, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -16, -32, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16,
                15, 32, 32),
            SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -16, 0, 240, 160, PAGE(1, 960, 0), PALETTE(9), 16, 15, 32, 32),
        }},
    },
};

static SPRITE_ANIM_OF(1, 2) s_LightAnim1 = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -16, 240, 192, PAGE(1, 960, 0), PALETTE(10), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 240, 224, PAGE(1, 960, 0), PALETTE(10), 16, 15, 32, 31),
        }},
    },
};

static SPRITE_ANIM(6) s_BoltAnim = {
    SPRITE_ANIM_MARK, 6, {
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 0, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 32, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 64, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 96, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 128, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
        SPRITE_FRAME(SPRITE_TRANS, -16, -128, 160, 128, PAGE(1, 768, 0), PALETTE(4), 32, 32, 128, 127),
    },
};

static SPRITE_ANIM_OF(1, 2) s_OrbAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -16, -16, 240, 64, PAGE(1, 960, 0), PALETTE(8), 16, 15, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -16, 240, 96, PAGE(1, 960, 0), PALETTE(8), 16, 15, 32, 32),
        }},
    },
};

static SPRITE_ANIM(12) s_BurstAnim0 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_BurstAnim1 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_BurstAnim2 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(12) s_BurstAnim3 = {
    SPRITE_ANIM_MARK, 12, {
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 1, PAGE(1, 832, 0), PALETTE(1)),
        SPRITE_ROW_64(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 2, PAGE(1, 832, 0), PALETTE(1)),
    },
};

static SPRITE_ANIM(16) s_BurstAnim4 = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_ROW_64(SPRITE_TRANS, 0, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_ROW_64(SPRITE_TRANS, 1, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_ROW_64(SPRITE_TRANS, 2, PAGE(1, 896, 0), PALETTE(5)),
        SPRITE_ROW_64(SPRITE_TRANS, 3, PAGE(1, 896, 0), PALETTE(5)),
    },
};

SpriteRenderDesc g_MagicBurst = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicBurstFrames[5] = {
    (SpriteAnim*)&s_BurstAnim0,
    (SpriteAnim*)&s_BurstAnim1,
    (SpriteAnim*)&s_BurstAnim2,
    (SpriteAnim*)&s_BurstAnim3,
    (SpriteAnim*)&s_BurstAnim4,
};
SpriteRenderDesc g_MagicBolt = {(SpriteAnim*)&s_BoltAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicBoltOrder[48] = {
    0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2, 3, 4, 5, 0, 1, 2,
    3, 4, 5, 0, 1, 2, 3, 4, 5,
};
SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicLight = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicLightFrames[2] = {(SpriteAnim*)&s_LightAnim0, (SpriteAnim*)&s_LightAnim1};
ModelRenderDesc g_MagicBlast = {0, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
SpriteRenderDesc g_MagicBlastLight = {(SpriteAnim*)&s_LightAnim1, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicLightning = {0, {128, 128, 128, SPRITE_POLY}};
SpriteAnim* g_MagicLightningFrames[2] = {(SpriteAnim*)&s_LightningAnim0, (SpriteAnim*)&s_LightningAnim1};
s16 g_MagicLightningOrder[28] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
};
ModelRenderDesc g_MagicPillar = {g_AtomicPillarModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicBallLevel = 0;
s16 g_MagicBallStep = 0;
VECTOR g_MagicBallScale = {0x2C00, 0x2C00, 0x2C00};
VECTOR g_MagicBallStarScale = {0x1200, 0x1200, 0x1200};
ModelRenderDesc g_MagicBallShell = {0, MODEL_SEMI_TRANS, 0, 0, TPAGE(0, 1, 0, 0), 0};
ModelRenderDesc g_MagicBall = {0, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
s32* g_MagicBallShellModels[5] = {
    g_AtomicBallShellModel1, g_AtomicBallShellModel2, g_AtomicBallShellModel3, g_AtomicBallShellModel4,
    g_AtomicBallShellModel5,
};
s16 g_MagicBallShellOrder[] = {
    0, 1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 1, 1, 2, 2, 3, 3, 4, 4, 1, 1, 2, 2, 3, 3, 4, 4, 1, 2, 3, 4,
};
s16 g_MagicFloorLevel = 0;
ModelRenderDesc g_MagicFloor = {g_AtomicFloorModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};

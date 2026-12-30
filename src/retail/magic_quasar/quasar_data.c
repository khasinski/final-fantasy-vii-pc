//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect quasar.
#define PALETTE_ROW 482
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 960, 0)

extern s32 g_QuasarRingModel[];
extern s32 g_QuasarRockModel[];
extern s32 g_QuasarRockModel2[];
extern s32 g_QuasarRockModel3[];
extern s32 g_QuasarRockModel4[];
extern s32 g_QuasarRockModel5[];
extern s32 g_QuasarRockModel6[];
extern s32 g_QuasarStormModel[];
extern s32 g_QuasarStormModel2[];
extern s32 g_QuasarStormModel3[];
extern s32 g_QuasarStormModel4[];
extern s32 g_QuasarStormModel5[];
extern s32 g_QuasarStormModel6[];
extern s32 g_QuasarStormModel7[];
extern s32 g_QuasarStormModel8[];
extern s32 g_QuasarStormModel9[];
extern s32 g_QuasarStormModel10[];

// g_MagicOrbFrame starts at 0 and goes up only once, so the last five frames are never seen.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(2) frame0;
    SPRITE_FRAME_OF(8) frame1;
    SPRITE_FRAME_OF(2) frame2to6[5];
} s_OrbAnim = {
    SPRITE_ANIM_MARK, 7,
    {0, 2, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 0, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 192, 0, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
    }},
    {0, 8, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -64, 224, 192, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -32, 0, 224, 192, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -64, 224, 192, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 63),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 0, 0, 224, 192, TEXTURE_PAGE, PALETTE(3), 32, 31, 64,
            63),
        SPRITE_QUAD(SPRITE_TRANS, -64, -64, 224, 128, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
        SPRITE_QUAD(SPRITE_FLIP_V | SPRITE_TRANS, -64, 0, 224, 128, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 32, -64, 224, 128, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
        SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_FLIP_V | SPRITE_TRANS, 32, 0, 224, 128, TEXTURE_PAGE, PALETTE(3), 32, 31,
            64, 64),
    }},
    {
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 64, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 192, 64, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 192, 128, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 64),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 192, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 63),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 192, 192, TEXTURE_PAGE, PALETTE(3), 32, 32, 64, 63),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 224, 0, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 224, 0, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
        }},
        {0, 2, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 224, 64, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
            SPRITE_QUAD(SPRITE_FLIP_U | SPRITE_TRANS, 0, -32, 224, 64, TEXTURE_PAGE, PALETTE(3), 32, 31, 64, 64),
        }},
    },
};

static SPRITE_ANIM(1) s_CircleAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 1, TEXTURE_PAGE, PALETTE(5)),
    },
};

static SPRITE_ANIM(1) s_BallAnim = {
    SPRITE_ANIM_MARK, 1, {
        SPRITE_CELL(64, SPRITE_TRANS, 2, 0, TEXTURE_PAGE, PALETTE(2)),
    },
};

SPRITE_ANIM(16) g_MagicBoltFrames = {
    SPRITE_ANIM_MARK, 16, {
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 32, 32),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 64, 64),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 64, 64),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 112, 112),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 112, 112),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 128, 128),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 160, 160),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 160, 160),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 192, 192),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 192, 192),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 0, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 16, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 32, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 48, 0, TEXTURE_PAGE, PALETTE(0), 16, 16, 240, 240),
    },
};

SPRITE_ANIM(8) g_MagicThinBoltFrames = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 64, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 80, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 80, 80),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 96, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 120, 120),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 112, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 144, 144),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 64, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 168, 168),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 80, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 208, 208),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 96, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 240, 240),
        SPRITE_FRAME(SPRITE_TRANS, -8, 0, 112, 0, TEXTURE_PAGE, PALETTE(1), 16, 16, 240, 240),
    },
};

// g_MagicImpactExactFrameCount is its number of frames.
static SPRITE_ANIM(8) s_ImpactExactAnim = {
#include "../magic/anim_sprite_8.h"
};

SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ImpactExactAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBolt = {0, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicBoltScale = {0x1000, 0x1000, 0x1000};
// The numbers count from 1, but frameIndex from 0: the first pictures are never seen, and 16 and 8 are behind the last.
// The first words of the next animation stand there, which draw nothing, so the bolts go out in every fourth frame.
static u16 s_BoltOrder0[20] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 13, 14, 15, 16};
static u16 s_BoltOrder1[12] = {1, 2, 3, 4, 5, 6, 7, 8, 5, 6, 7, 8};
u16* g_MagicBoltOrder[2] = {s_BoltOrder0, s_BoltOrder1};
SpriteRenderDesc g_MagicBall = {(SpriteAnim*)&s_BallAnim, {128, 128, 128, SPRITE_POLY}};
ModelRenderDesc g_MagicRing = {g_QuasarRingModel, MODEL_SEMI_TRANS | MODEL_NO_CULL, 0, 128, PAGE(1, 0, 0), 0};
ModelRenderDesc g_MagicRock = {0, 0, 0, 128, PAGE(1, 0, 0), 0};
s32* g_MagicRockModels[6] = {
    g_QuasarRockModel, g_QuasarRockModel2, g_QuasarRockModel3, g_QuasarRockModel4, g_QuasarRockModel5,
    g_QuasarRockModel6,
};
s16 g_MagicStormLevel = 0;
ModelRenderDesc g_MagicStorm = {0, 0, 0, 0, PAGE(1, 0, 0), 0};
s32* g_MagicStormModels[10] = {
    g_QuasarStormModel, g_QuasarStormModel2, g_QuasarStormModel3, g_QuasarStormModel4, g_QuasarStormModel5,
    g_QuasarStormModel6, g_QuasarStormModel7, g_QuasarStormModel8, g_QuasarStormModel9, g_QuasarStormModel10,
};
SpriteRenderDesc g_MagicCircle = {(SpriteAnim*)&s_CircleAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicCircleLevel = 16;
SpriteRenderDesc g_MagicOrb = {(SpriteAnim*)&s_OrbAnim, {128, 128, 128, SPRITE_POLY}};
s16 g_MagicOrbFrame = 0;
s16 g_MagicOrbLevel = 16;

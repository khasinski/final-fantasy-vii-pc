//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect lasboss, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/lasboss.h"
#include "../magic/camera_script.h"

s32 g_LasbossPrimBuffer[16384];
u32 g_LasbossTexture[35914];
extern s32 g_LasbossChargeModel[];
extern s32 g_LasbossStarburstModel[];
extern s32 g_LasbossBeamModel[];
extern s32 g_LasbossTunnelModel[];

static SPRITE_ANIM_OF(1, 4) s_SparkAnim = {
    SPRITE_ANIM_MARK, 1, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(1), -32, -32, 192, 192, PAGE(1, 896, 0), PALETTE(6), 32, 32, 32,
                32),
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(1), 0, -32, 224, 192, PAGE(1, 896, 0), PALETTE(6), 32, 31, 32,
                32),
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(1), -32, 0, 192, 224, PAGE(1, 896, 0), PALETTE(6), 32, 32, 32,
                31),
            SPRITE_QUAD(SPRITE_TRANS | SPRITE_PALETTE(1), 0, 0, 224, 224, PAGE(1, 896, 0), PALETTE(6), 32, 31, 32, 31),
        }},
    },
};

// g_MagicBoltFrameCount is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(8) frame0;
    SPRITE_FRAME_OF(7) frame1;
    SPRITE_FRAME_OF(4) frame2;
    SPRITE_FRAME_OF(5) frame3;
} s_BoltAnim = {
    SPRITE_ANIM_MARK, 4,
    {0, 8, {
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 32, 0, 32, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 32, 32, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 64, 0, 64, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 64, 32, 64, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 96, 0, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 96, 32, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
    }},
    {0, 7, {
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 32, 64, 32, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 96, 32, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 0, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 64, 96, 64, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 96, 96, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 96, 64, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
    }},
    {0, 4, {
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 160, 32, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 64, 160, 64, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 96, 160, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 96, 128, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
    }},
    {0, 5, {
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 0, PAGE(1, 768, 0), PALETTE(0), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 224, 32, PAGE(1, 768, 0), PALETTE(0), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 64, 224, 64, PAGE(1, 768, 0), PALETTE(0), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 96, 224, 96, PAGE(1, 768, 0), PALETTE(0), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 96, 192, 96, PAGE(1, 768, 0), PALETTE(0), 32, 32, 32, 32),
    }},
};

// g_MagicImpactExactFrameCount is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(4) frame0to4[5];
    SPRITE_FRAME_OF(3) frame5to6[2];
    SPRITE_FRAME_OF(2) frame7;
} s_ChargeSparkAnim = {
    SPRITE_ANIM_MARK, 8,
    {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 224, 128, PAGE(1, 768, 0), PALETTE(1), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 192, 160, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 160, PAGE(1, 768, 0), PALETTE(1), 32, 31, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 192, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 192, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
        }},
    },
    {
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 192, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
        }},
        {0, 3, {
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 224, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 192, PAGE(1, 768, 0), PALETTE(1), 32, 32, 32, 32),
        }},
    },
    {0, 2, {
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 224, PAGE(1, 768, 0), PALETTE(1), 32, 31, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, 0, -32, 224, 192, PAGE(1, 768, 0), PALETTE(1), 32, 31, 32, 32),
    }},
};

// g_MagicSmokeFrameCount is its number of frames.
static SPRITE_ANIM_OF(7, 4) s_SmokeAnim = {
    SPRITE_ANIM_MARK, 7, {
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 192, 128, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 224, 128, PAGE(1, 896, 0), PALETTE(5), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 192, 160, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 224, 160, PAGE(1, 896, 0), PALETTE(5), 32, 31, 32, 32),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 0, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 32, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 0, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 32, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 64, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 96, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 64, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 96, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
        }},
        {0, 4, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 128, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 160, 192, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 128, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 160, 224, PAGE(1, 896, 0), PALETTE(5), 32, 32, 32, 31),
        }},
    },
};

// g_MagicDustFrameCount is its number of frames.
static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(14) frame0to2[3];
    SPRITE_FRAME_OF(15) frame3;
    SPRITE_FRAME_OF(16) frame4;
    SPRITE_FRAME_OF(14) frame5;
} s_DustAnim = {
    SPRITE_ANIM_MARK, 6,
    {
        {0, 14, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -64, 32, 0, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -64, 64, 0, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -64, 96, 0, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 32, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 64, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -32, 96, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 32, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 64, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 96, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 32, 32, 96, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 64, 96, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -32, 0, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, 0, 0, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 96, 96, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
        }},
        {0, 14, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -64, 160, 0, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -64, 192, 0, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -64, 224, 0, PAGE(1, 896, 0), PALETTE(4), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -32, 128, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 160, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 192, 32, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -32, 224, 32, PAGE(1, 896, 0), PALETTE(4), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, 0, 128, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 160, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 192, 64, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 224, 64, PAGE(1, 896, 0), PALETTE(4), 32, 31, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 32, 160, 96, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 192, 96, PAGE(1, 896, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 224, 96, PAGE(1, 896, 0), PALETTE(4), 32, 31, 32, 32),
        }},
        {0, 14, {
            SPRITE_QUAD(SPRITE_TRANS, -32, -64, 32, 0, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -64, 64, 0, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -64, 96, 0, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, -32, 0, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, -32, 32, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, -32, 64, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, -32, 96, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -64, 0, 0, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 0, 32, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 0, 64, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 0, 96, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, -32, 32, 32, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 0, 32, 64, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
            SPRITE_QUAD(SPRITE_TRANS, 32, 32, 96, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        }},
    },
    {0, 15, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -64, 160, 0, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -64, 192, 0, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, -64, 224, 0, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, -32, 128, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 160, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -32, 192, 32, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, -32, 224, 32, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, 0, 128, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 160, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 192, 64, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, 0, 224, 64, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 32, 160, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 192, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, 32, 224, 96, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, 32, 128, 96, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
    }},
    {0, 16, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -64, 32, 128, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -64, 64, 128, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, -64, 96, 128, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, -32, 0, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 32, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -32, 64, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_PLAIN_QUAD(SPRITE_TRANS, 32, -32, 248, 224, PAGE(1, 960, 0), PALETTE(4), 0, 0),
        SPRITE_QUAD(SPRITE_TRANS, 32, -32, 96, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, 0, 0, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 32, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 64, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, 0, 96, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, 32, 0, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, -32, 32, 32, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 64, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, 32, 32, 96, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
    }},
    {0, 14, {
        SPRITE_QUAD(SPRITE_TRANS, -32, -64, 160, 128, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -64, 192, 128, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, -64, 224, 128, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, -32, 128, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, -32, 160, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, -32, 192, 160, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, -32, 224, 160, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -64, 0, 128, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 0, 160, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 0, 0, 192, 192, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, 32, 0, 224, 192, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 32),
        SPRITE_QUAD(SPRITE_TRANS, -32, 32, 160, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, 0, 32, 192, 224, PAGE(1, 960, 0), PALETTE(4), 32, 32, 32, 31),
        SPRITE_QUAD(SPRITE_TRANS, 32, 32, 224, 224, PAGE(1, 960, 0), PALETTE(4), 32, 31, 32, 31),
    }},
};

s16 g_MagicTunnelScale = 0x3000;
s16 g_MagicCameraScript[] = {
    CAM_SET_POS(CAM_TARGET, 0, -1000, -1000),
    CAM_SET_POS(CAM_EYE, 0, -2000, 6000),
    CAM_HOLD(CAM_TARGET, 40),
    CAM_HOLD(CAM_EYE, 40),
    CAM_SET_POS(CAM_EYE, 4000, -2000, 12000),
    CAM_HOLD(CAM_TARGET, 30),
    CAM_HOLD(CAM_EYE, 30),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_MOVE_TO(CAM_TARGET, 10, 0, -1000, 2000),
    CAM_DOLLY_TO(CAM_EYE, 10, 8000, -1000, 6000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_HOLD(CAM_TARGET, 19),
    CAM_HOLD(CAM_EYE, 19),
    CAM_SET_POS(CAM_TARGET, 0, -500, 1000),
    CAM_SET_POS(CAM_EYE, 8000, -1000, 1000),
    CAM_HOLD(CAM_TARGET, 80),
    CAM_HOLD(CAM_EYE, 80),
    CAM_END,
};
// Where the primitives of a frame go, in turn
void* g_MagicPageTable[2] = {g_LasbossPrimBuffer, g_LasbossTexture};
SpriteRenderDesc g_MagicSpark = {(SpriteAnim*)&s_SparkAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicImpactExact = {(SpriteAnim*)&s_ChargeSparkAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicBolt = {(SpriteAnim*)&s_BoltAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
ModelRenderDesc g_MagicCharge = {g_LasbossChargeModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicSparkVelocity = {0, 0, -300};
SpriteRenderDesc g_MagicSmoke = {(SpriteAnim*)&s_SmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicStarburstScale = {0x6000, 0x6000, 0x6000};
ModelRenderDesc g_MagicStarburst = {
    g_LasbossStarburstModel, MODEL_SEMI_TRANS | MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
VECTOR g_MagicBeamScale = {0x1800, 0x3000, 0x1800};
SVECTOR g_MagicBeamRotation = {0x400, 0x800, 0};
ModelRenderDesc g_MagicBeam = {
    g_LasbossBeamModel, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicTunnelRotation = {0x400, 0x800, 0};
ModelRenderDesc g_MagicTunnel = {
    g_LasbossTunnelModel, MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0,
};

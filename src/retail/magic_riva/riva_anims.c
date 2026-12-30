//! PSYQ=3.3 CC1=2.6.3
// Animations and settings of the effect riva.
#define PALETTE_ROW 484
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 896, 0)

typedef struct MagicSplash MagicSplash;

extern SVECTOR g_RivaTidalShape[];
extern SVECTOR g_RivaTidalShape2[];
extern SVECTOR g_RivaTidalShape3[];
extern SVECTOR g_RivaTidalShape4[];
extern SVECTOR g_RivaTidalShape5[];
extern SVECTOR g_RivaTidalShape6[];
extern SVECTOR g_RivaTidalShape7[];

SVECTOR* g_MagicTidalShapes[7] = {
    g_RivaTidalShape, g_RivaTidalShape2, g_RivaTidalShape3, g_RivaTidalShape4, g_RivaTidalShape5, g_RivaTidalShape6,
    g_RivaTidalShape7,
};

// g_MagicSprayFrames is its number of frames.
SPRITE_ANIM(8) g_RivaSprayAnim = {
    SPRITE_ANIM_MARK, 8, {
        SPRITE_CELL(32, SPRITE_TRANS, 0, 7, TEXTURE_PAGE, PALETTE(0)),
        SPRITE_FRAME(SPRITE_TRANS, -16, -18, 32, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -20, 64, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -22, 96, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -24, 128, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -26, 160, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -28, 192, 224, TEXTURE_PAGE, PALETTE(0), 32, 32, 32, 31),
        SPRITE_FRAME(SPRITE_TRANS, -16, -30, 224, 224, TEXTURE_PAGE, PALETTE(0), 32, 31, 32, 31),
    },
};

SVECTOR* g_MagicTidalSteps = (SVECTOR*)g_MagicTexture;
MagicSplash* g_MagicSplashes = (MagicSplash*)g_MagicTexture;
SVECTOR g_MagicSceneRotation = {0, 0, 0};

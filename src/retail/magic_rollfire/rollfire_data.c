//! PSYQ=3.3 CC1=2.6.3
// Animations, descriptors and settings of the effect rollfire.
#include "../magic/effect_data.h"

typedef struct MagicRollScratch MagicRollScratch;

static struct {
    s32 mark;
    s32 frameCount;
    SPRITE_FRAME_OF(4) frame0;
    SPRITE_FRAME_OF(6) frame1to4[4];
    SPRITE_FRAME_OF(7) frame5to6[2];
    SPRITE_FRAME_OF(6) frame7to8[2];
    SPRITE_FRAME_OF(2) frame9;
} s_FlameAnim = {
#include "../magic/anim_fire_10.h"
};

SpriteRenderDesc g_MagicFlame = {(SpriteAnim*)&s_FlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SVECTOR* g_MagicFlamePos = (SVECTOR*)getScratchAddr(0);
SVECTOR g_MagicNozzles[4] = {{-300, 150, 0}, {-50, 300, 0}, {50, 300, 0}, {300, 150, 0}};
MagicRollScratch* g_MagicScratch = (MagicRollScratch*)getScratchAddr(0);

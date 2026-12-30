//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect mgbeam, after its pictures and models.
#include "../magic/effect_data.h"

#define TEXTURE_PAGE PAGE(1, 768, 0)

extern SpriteAnim g_MgbeamPuffAnim;
extern s32 g_MgbeamBoltModel[];

// g_MagicMuzzleFrames is its number of frames.
static SPRITE_ANIM(4) s_MuzzleAnim = {
    SPRITE_ANIM_MARK, 4, {
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 0, 0, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 64, 0, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 128, 0, TEXTURE_PAGE, PALETTE(0), 64, 64, 64, 63),
        SPRITE_FRAME(SPRITE_TRANS, -32, -32, 192, 0, TEXTURE_PAGE, PALETTE(0), 64, 63, 64, 63),
    },
};

SpriteRenderDesc g_MagicMuzzle = {(SpriteAnim*)&s_MuzzleAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicMuzzleAngles = {0, -0x400, 0};
VECTOR g_MagicMuzzleScale = {0x2000, 0x2000, 0x2000};
SpriteRenderDesc g_MagicPuff = {&g_MgbeamPuffAnim, {128, 128, 128, SPRITE_POLY}};
VECTOR g_MagicBoltScale = {0x500, 0x500, 0x500};
ModelRenderDesc g_MagicBolt = {g_MgbeamBoltModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBoltAngles = {-0x400, 0, 0};

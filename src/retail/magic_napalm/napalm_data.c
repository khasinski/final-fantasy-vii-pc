//! PSYQ=3.3 CC1=2.6.3
// The animations, descriptors and settings of the effect napalm, after its pictures and models.
#define PALETTE_ROW 481
#include "../magic/effect_data.h"
#include "../magic/napalm.h"

extern s32 g_NapalmMissileModel[];
extern s32 g_NapalmBlastModel[];

#include "../magic/anims_missile.h"

static SPRITE_ANIM(7) s_DebrisAnim = {
    SPRITE_ANIM_MARK, 7, {
        SPRITE_CELL(32, 0, 6, 0, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(32, 0, 6, 1, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(32, 0, 6, 2, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 12, 6, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 13, 6, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 12, 7, PAGE(1, 896, 0), PALETTE(1)),
        SPRITE_CELL(16, 0, 13, 7, PAGE(1, 896, 0), PALETTE(1)),
    },
};

SpriteRenderDesc g_MagicPuff = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteAnim* g_MagicPuffAnims[2] = {(SpriteAnim*)&s_PuffAnim0, (SpriteAnim*)&s_PuffAnim1};
s16 g_MagicPuffSizes[2] = {0x1800, 0x2000};
SpriteRenderDesc g_MagicDust = {(SpriteAnim*)&s_DustAnim, {64, 64, 64, SPRITE_POLY_TRANS}};
VECTOR g_MagicMissileScale = {0x1000, 0x1000, 0x1000};
ModelRenderDesc g_MagicMissile = {g_NapalmMissileModel, MODEL_DEPTH_CUE, 0, 0, PAGE(1, 0, 0), 0};
SVECTOR g_MagicMissileAngles = {-0x400, 0, 0};
SpriteRenderDesc g_MagicFlame = {(SpriteAnim*)&s_FlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicTail = {(SpriteAnim*)&s_TailAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDebris = {(SpriteAnim*)&s_DebrisAnim, {128, 128, 128, SPRITE_POLY}};
SVECTOR g_MagicBlastRotation = {0, 0, 0};
ModelRenderDesc g_MagicBlast = {g_NapalmBlastModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, PAGE(1, 0, 0), 0};
s16 g_MagicExplosionLevel = 8;
ModelRenderDesc g_MagicExplosion = {g_MagicExplosionModel, 0, 0, 128, PAGE(1, 0, 0), 0};

//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect hiwind, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/hiwind.h"

extern SpriteAnim g_HiwindImpactAnim;
extern SpriteAnim g_HiwindFlameAnim;
extern SpriteAnim g_HiwindSmokeAnim;
extern s32 g_HiwindBombModel[];
extern s32 g_HiwindBlastModel[];

SpriteRenderDesc g_MagicImpact = {&g_HiwindImpactAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
s16 g_MagicFlashLevel = 240;
SpriteRenderDesc g_MagicFlame = {&g_HiwindFlameAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicFlameScale = {0x4000, 0x4000, 0x4000};
SpriteRenderDesc g_MagicSmoke = {&g_HiwindSmokeAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
VECTOR g_MagicBombScale = {0x2000, 0x2000, 0x2000};
ModelRenderDesc g_MagicBomb = {g_HiwindBombModel, MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicBombAngles = {0, 0x400, 0};
ModelRenderDesc g_MagicBlast = {
    g_HiwindBlastModel, MODEL_NO_CULL | MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS, 0, 0, TPAGE(0, 1, 0, 0), 0,
};
SVECTOR g_MagicBlastAngles = {0, 0, 0};
VECTOR g_MagicBlastScale = {0, 0x4000, 0};
s16 g_MagicHits = 0;

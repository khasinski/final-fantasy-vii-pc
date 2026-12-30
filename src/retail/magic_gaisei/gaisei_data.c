//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect gaisei, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/gaisei.h"

extern SpriteAnim g_GaiseiDebrisAnim;
extern s32 g_GaiseiBlastModel[];
extern s32 g_GaiseiGlowModel[];
s32 g_GaiseiGroundModel[1]; // g_MagicGroundModel of the code

TILE g_MagicStageTile = {PACKET_TAG(0), 0, 0, 0, 0, 0, 0, 196, 256};
// not used
RECT g_MagicUnusedArea = {768, 0, 128, 128};
SpriteRenderDesc g_MagicDebris = {&g_GaiseiDebrisAnim, {128, 128, 128, SPRITE_POLY}};
SpriteRenderDesc g_MagicSmoke = {0, {128, 128, 128, SPRITE_POLY_TRANS}};
#ifndef RETAIL_JP
SpriteAnim* g_MagicSmokeAnims[2] = {&g_GaiseiFlameAnim, &g_GaiseiSmokeAnim};
#endif
SVECTOR g_MagicBlastAngles = {0, 0, 0};
ModelRenderDesc g_MagicBlast = {g_GaiseiBlastModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
SVECTOR g_MagicGlowAngles = {0, 0, 0};
ModelRenderDesc g_MagicGlow = {g_GaiseiGlowModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
#ifndef RETAIL_JP // there the ground makes no splash when it breaks
VECTOR g_MagicSplashScale = {0x1000, -0x800, 0x1000};
SVECTOR g_MagicSplashAngles = {0, 0, 0};
ModelRenderDesc g_MagicSplash = {g_GaiseiGroundModel, 0, 0, 96, TPAGE(0, 1, 0, 0), 0};
#endif
VECTOR g_MagicGroundScale = {0x1000, 0x1000, 0x1000};
SVECTOR g_MagicGroundAngles = {0, 0, 0};
// not used
s32 g_MagicUnusedCount = 8;
ModelRenderDesc g_MagicGround = {g_GaiseiGroundModel, 0, 0, 128, TPAGE(0, 1, 0, 0), 0};
s16 g_MagicFlashLevel = 128;
// not used
ModelRenderDesc g_MagicUnusedModel = {0, MODEL_NO_CULL | MODEL_DEPTH_CUE, 0, 0, TPAGE(0, 1, 0, 0), 0};
RECT g_MagicPageArea = {832, 0, 192, 256};
RECT g_MagicPageSource = {0, 10400, 0, 0}; // only y is read: how far away the ground is drawn
// Black with the bit for translucency. The second one is the texel of g_MagicStageCover.
u16 g_MagicPicturePixels[2] = {0x8000, 0x8000};
RECT g_MagicPicture = {830, 255, 2, 1};

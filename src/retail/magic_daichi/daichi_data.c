//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect daichi, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/daichi.h"

typedef struct MagicRibbonWork MagicRibbonWork; // of daichi.c

SpriteRenderDesc g_MagicSparkle = {&g_MagicSparkles, {128, 128, 128, SPRITE_POLY_TRANS}};
MagicRibbonWork* g_MagicRibbonWork = (MagicRibbonWork*)getScratchAddr(0);
SVECTOR* g_MagicRibbonPoint = (SVECTOR*)getScratchAddr(0);

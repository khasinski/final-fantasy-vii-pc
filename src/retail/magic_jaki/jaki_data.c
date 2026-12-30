//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect jaki, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/effect_prims.h"

extern SpriteAnim g_JakiSparkAnim;
extern SpriteAnim g_JakiStreakAnim;

SpriteRenderDesc g_MagicSpark = {&g_JakiSparkAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicStreak = {&g_JakiStreakAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
MATRIX g_MagicStreakTurn = {{{0x1000, 0, 0}, {0, 0, -0x1000}, {0, 0x1000, 0}}, {0, 0, 0}};
// A white screen, not used
TILE g_MagicUnusedFlash[2] = {
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
    {PRIM_LENGTH(3), 255, 255, 255, PRIM_TILE | PRIM_TRANS, 0, 0, VIEW_WIDTH, VIEW_HEIGHT},
};

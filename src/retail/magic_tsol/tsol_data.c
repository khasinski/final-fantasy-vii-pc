//! PSYQ=3.3 CC1=2.6.3
// Descriptors and settings of the effect tsol.
#include "../magic/effect_data.h"
BattleSpriteDesc g_MagicSpark = {
    -16, -16, 0, 32, 31, 31, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 768, 256), getClut(112, 490),
};
s32 g_MagicSparkStates[6] = {1, 1, 1, 1, 1, 1};
s32 g_MagicSparkOffsets[6] = {-200, -110, -20, 70, 160, 250};
MATRIX g_MagicSparkMatrix = {IDENTITY_ROTATION, {0, 0, 0}};

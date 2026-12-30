//! PSYQ=3.3 CC1=2.6.3
// The descriptors and settings of the effect brizag2, after its pictures and models.
#include "../magic/effect_data.h"
#include "../magic/brizag2.h"
#include "../magic/brizag_arc.h"
#include "../magic/brizag_rounds.h"

extern SpriteAnim g_Brizag2VapourAnim;
extern SpriteAnim g_Brizag2DustAnim;

s32 g_MagicArcColors[4 * ARC_PALETTES] = {
#include "../magic/brizag_arc_colors.h"
};
MagicArcEffect g_MagicArcs[ARC_COUNT] = {
    {0, 0, -1500, 2600, 72, 2, 1, 12, 72, 38, 30, 8, 2700, 200, 18, 4},
    {1, 0, -1250, 2800, 56, 2, 1, 16, 56, 40, 32, 8, 2600, 220, 20, 8},
    {1, 0, -1800, 1800, 56, 2, 1, 22, 56, 42, 34, 8, 2550, 290, 28, 4},
    {0, 0, -410, 1000, 48, 2, 1, 18, 48, 40, 30, 10, 2100, 90, 12, 0},
    {1, 0, -2550, 4000, 64, 2, 1, 16, 64, 34, 24, 10, 2000, 130, 26, 4},
    {2, 0, -1900, 3000, 48, 2, 1, 18, 48, 40, 34, 6, 2200, 180, 22, 16},
    {2, 0, -1300, 2400, 96, 2, 1, 20, 96, 36, 30, 8, 2580, 200, 22, 28},
    {1, 0, -2050, 3900, 56, 2, 1, 16, 56, 26, 20, 6, 2480, 180, 16, 0},
    {2, 0, -700, 2600, 48, 2, 1, 16, 48, 28, 20, 8, 2200, 158, 22, 20},
    {0, 0, -1750, 2200, 64, 2, 1, 22, 64, 42, 34, 8, 2300, 200, 20, 12},
    {0, 0, -1550, 100, 72, 2, 1, 14, 72, 28, 20, 8, 2450, 180, 18, 8},
    {2, 0, -1950, 800, 56, 4, 1, 18, 56, 32, 24, 8, 2250, 178, 24, 16},
    {0, 0, -1200, 400, 128, 2, 1, 24, 128, 32, 26, 6, 2400, 108, 12, 0},
    {1, 0, -1150, 2400, 128, 2, 1, 16, 128, 26, 20, 6, 2550, 220, 26, 20},
    {3, 0, -2100, 2000, 96, 2, 1, 12, 96, 26, 20, 6, 2350, 140, 12, 8},
    {3, 0, -600, 3400, 108, 2, 1, 12, 108, 26, 20, 6, 2250, 140, 12, 4},
    {3, 0, -1950, 4000, 64, 2, 1, 18, 64, 24, 18, 6, 2400, 120, 10, 8},
    {2, 0, -2220, 3600, 56, 2, 1, 20, 56, 36, 30, 6, 1900, 160, 14, 12},
};
BattleSpriteDesc g_MagicFlareSprites[] = {
    {-64, -64, 0, 0, 127, 127, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 832, 0), PALETTE(4)},
    {-64, -64, 128, 0, 127, 127, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 832, 0), PALETTE(13)},
    {-64, -64, 0, 128, 127, 127, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 832, 0), PALETTE(11)},
    {-64, -64, 128, 128, 127, 127, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 832, 0), PALETTE(10)},
    {-32, -32, 0, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(12)},
    {-32, -32, 64, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(3)},
    {-32, -32, 128, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(8)},
    {-80, -80, 192, 0, 63, 63, 128, 128, 128, SPRITE_POLY_TRANS, PAGE(1, 896, 0), PALETTE(9)},
};
// of each part: its sprite, its place on the line of the flare (0x1000: the end), its size
s32 g_MagicFlareParts[FLARE_PARTS * 3] = {
    0, 0x2C0, 0x1280,
    1, 0x310, 0x1100,
    2, 0xA00, 0xE00,
    3, 0xC00, 0x1200,
    4, 0x800, 0x1000,
    5, 0x7C0, 0x1100,
    5, 0x700, 0x1000,
    5, 0x680, 0xE00,
    6, 0x640, 0x1220,
    7, 0x200, 0x1000,
};
VECTOR g_MagicPlumeWay = {0, -0x1000, 0};
SpriteRenderDesc g_MagicRisingPlume = {&g_Brizag2VapourAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicPlume = {&g_Brizag2VapourAnim, {128, 128, 128, SPRITE_POLY_TRANS}};
SpriteRenderDesc g_MagicDust = {&g_Brizag2DustAnim, {128, 128, 128, SPRITE_POLY_TRANS}};

#include "../magic/brizag_spike_tables.h"

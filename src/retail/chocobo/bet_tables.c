#include "chocobo_retail.h"

// The price of no to three tickets in the classes C to S.
s32 g_ChocoboBetCost[NUM_CHOCOBO_CLASSES][CHOCOBO_MAX_BETS + 1] = {
    {0, 100, 200, 300},
    {0, 200, 400, 600},
    {0, 300, 600, 900},
    {0, 500, 1000, 1500},
};

// Both frame buffers.
RECT g_ChocoboBetScreen = {0, 0, 320, 480};

// How the racer in the preview is turned, in 256ths of a circle.
s32 g_ChocoboPreviewPitch = 64;
s32 g_ChocoboPreviewYaw = 0;
s32 g_ChocoboPreviewRoll = 128;

// Covers the whole screen; ChocoboDrawFade sets the colour.
POLY_F4 g_ChocoboFadePoly = {PACKET_TAG(5), 0, 0, 0, PRIM_F4_SEMI, 0, 0, 320, 0, 0, 240, 320, 240};

// The screen lines of the first to the last racer.
s32 g_ChocoboResultRows[NUM_CHOCOBO] = {56, 90, 123, 153, 183, 213};

// The 15 tickets: the numbers of both racers, and the column and row on the board.
ChocoboBetPair g_ChocoboBetPairs[CHOCOBO_BET_COLUMNS * CHOCOBO_BET_ROWS] = {
    {0, 1, 0, 0},
    {0, 2, 1, 0},
    {0, 3, 2, 0},
    {0, 4, 3, 0},
    {0, 5, 4, 0},
    {1, 2, 0, 1},
    {1, 3, 1, 1},
    {1, 4, 2, 1},
    {1, 5, 3, 1},
    {2, 3, 4, 1},
    {2, 4, 0, 2},
    {2, 5, 1, 2},
    {3, 4, 2, 2},
    {3, 5, 3, 2},
    {4, 5, 4, 2},
};

// The background is wider than a texture page and has two parts.
SPRT g_ChocoboBetBackground = CHOCOBO_SPRITE(PRIM_SPRT, 0, 0, 0, 0, getClut(320, 492), 256, 231);
SPRT g_ChocoboBetBackgroundRight = CHOCOBO_SPRITE(PRIM_SPRT, 256, 0, 0, 0, getClut(320, 492), 64, 231);

// An empty textured triangle. Sprites have no texture page of their own: they use the one that it leaves.
POLY_FT3 g_ChocoboTexturePage = {PACKET_TAG(7), 0x80, 0x80, 0x80, PRIM_FT3};

s32 g_ChocoboPreviewFrame = 0;

// An 8-bit texture page in the lower half of the VRAM, with the blending mode for the panels that shine through.
#define PANEL_PAGE(abr, x) (1 << 7 | (abr) << 5 | 1 << 4 | (x) >> 6)

// Each corner has its texture coordinates; the packet starts at the lower left one.
#define PANEL(code, left, bottom, right, top, uLeft, vBottom, uRight, vTop, clut, tpage)                               \
    {PACKET_TAG(9), 0x80, 0x80, 0x80, code, left, bottom, uLeft, vBottom, clut, left, top, uLeft, vTop, tpage,               \
     right, bottom, uRight, vBottom, 0, right, top, uRight, vTop, 0}

// The frames of the bet menu, ten for each class.
POLY_FT4 g_ChocoboBetPanels[NUM_CHOCOBO_CLASSES * CHOCOBO_BET_PANELS] = {
    // Class C
    PANEL(PRIM_FT4, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(1, 320)), // Heading
    PANEL(PRIM_FT4, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(1, 320)), // Upper right
    PANEL(PRIM_FT4, 192, 60, 314, 38, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Speed
    PANEL(PRIM_FT4, 192, 83, 314, 61, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Stamina
    PANEL(PRIM_FT4, 192, 106, 314, 84, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Name
    PANEL(PRIM_FT4, 192, 208, 314, 107, 0, 181, 121, 80, getClut(320, 488), PANEL_PAGE(1, 320)), // Preview
    PANEL(PRIM_FT4, 192, 118, 212, 107, 44, 45, 63, 35, getClut(320, 487), PANEL_PAGE(1, 384)), // Its left corner
    PANEL(PRIM_FT4, 294, 118, 314, 107, 44, 57, 63, 47, getClut(320, 487), PANEL_PAGE(1, 384)), // Its right corner
    PANEL(PRIM_FT4, 192, 231, 314, 209, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Money
    PANEL(PRIM_FT4, 6, 231, 180, 152, 0, 78, 173, 0, getClut(320, 489), PANEL_PAGE(1, 320)), // Prizes
    // Class B
    PANEL(PRIM_FT4_SEMI, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(0, 320)), // Heading
    PANEL(PRIM_FT4_SEMI, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(0, 320)), // Upper right
    PANEL(PRIM_FT4_SEMI, 192, 60, 314, 38, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(0, 320)), // Speed
    PANEL(PRIM_FT4_SEMI, 192, 83, 314, 61, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(0, 320)), // Stamina
    PANEL(PRIM_FT4_SEMI, 192, 106, 314, 84, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(0, 320)), // Name
    PANEL(PRIM_FT4_SEMI, 192, 208, 314, 107, 0, 181, 121, 80, getClut(320, 488), PANEL_PAGE(0, 320)), // Preview
    PANEL(PRIM_FT4, 192, 118, 212, 107, 46, 44, 65, 34, getClut(320, 488), PANEL_PAGE(0, 384)), // Its left corner
    PANEL(PRIM_FT4, 294, 118, 314, 107, 46, 57, 65, 47, getClut(320, 488), PANEL_PAGE(0, 384)), // Its right corner
    PANEL(PRIM_FT4_SEMI, 192, 231, 314, 209, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(0, 320)), // Money
    PANEL(PRIM_FT4_SEMI, 6, 231, 180, 152, 0, 79, 173, 0, getClut(320, 489), PANEL_PAGE(0, 320)), // Prizes
    // Class A
    PANEL(PRIM_FT4_SEMI, 6, 37, 238, 3, 0, 209, 231, 178, getClut(320, 489), PANEL_PAGE(0, 320)), // Heading
    PANEL(PRIM_FT4_SEMI, 238, 37, 314, 3, 124, 109, 197, 78, getClut(320, 489), PANEL_PAGE(0, 320)), // Upper right
    PANEL(PRIM_FT4_SEMI, 192, 60, 314, 38, 124, 177, 243, 158, getClut(320, 488), PANEL_PAGE(0, 320)), // Speed
    PANEL(PRIM_FT4_SEMI, 192, 83, 314, 61, 124, 177, 243, 158, getClut(320, 488), PANEL_PAGE(0, 320)), // Stamina
    PANEL(PRIM_FT4_SEMI, 192, 106, 314, 84, 124, 177, 243, 158, getClut(320, 488), PANEL_PAGE(0, 320)), // Name
    PANEL(PRIM_FT4_SEMI, 192, 208, 314, 107, 0, 177, 120, 78, getClut(320, 488), PANEL_PAGE(0, 320)), // Preview
    PANEL(PRIM_FT4, 192, 118, 212, 107, 44, 45, 64, 35, getClut(320, 488), PANEL_PAGE(0, 384)), // Its left corner
    PANEL(PRIM_FT4, 294, 118, 314, 107, 44, 57, 64, 47, getClut(320, 488), PANEL_PAGE(0, 384)), // Its right corner
    PANEL(PRIM_FT4_SEMI, 192, 231, 314, 209, 124, 177, 243, 158, getClut(320, 488), PANEL_PAGE(0, 320)), // Money
    PANEL(PRIM_FT4_SEMI, 6, 231, 180, 152, 0, 77, 171, 0, getClut(320, 489), PANEL_PAGE(0, 320)), // Prizes
    // Class S
    PANEL(PRIM_FT4, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(1, 320)), // Heading
    PANEL(PRIM_FT4, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(1, 320)), // Upper right
    PANEL(PRIM_FT4, 192, 60, 314, 38, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Speed
    PANEL(PRIM_FT4, 192, 83, 314, 61, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Stamina
    PANEL(PRIM_FT4, 192, 106, 314, 84, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Name
    PANEL(PRIM_FT4, 192, 208, 314, 107, 0, 181, 121, 80, getClut(320, 488), PANEL_PAGE(1, 320)), // Preview
    PANEL(PRIM_FT4, 192, 118, 212, 107, 44, 46, 63, 35, getClut(320, 487), PANEL_PAGE(1, 384)), // Its left corner
    PANEL(PRIM_FT4, 294, 118, 314, 107, 44, 58, 63, 47, getClut(320, 487), PANEL_PAGE(1, 384)), // Its right corner
    PANEL(PRIM_FT4, 192, 231, 314, 209, 124, 187, 245, 166, getClut(320, 488), PANEL_PAGE(1, 320)), // Money
    PANEL(PRIM_FT4, 6, 231, 180, 152, 0, 79, 171, 0, getClut(320, 489), PANEL_PAGE(1, 320)), // Prizes
};

// The frames of the result screen, nine for each class.
POLY_FT4 g_ChocoboResultPanels[NUM_CHOCOBO_CLASSES * CHOCOBO_RESULT_PANELS] = {
    // Class C
    PANEL(PRIM_FT4, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(1, 320)), // Heading
    PANEL(PRIM_FT4, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(1, 320)), // Upper right
    PANEL(PRIM_FT4, 186, 75, 314, 49, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(1, 320)), // First place
    PANEL(PRIM_FT4, 186, 108, 314, 82, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(1, 320)), // Second place
    PANEL(PRIM_FT4, 192, 141, 314, 115, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Third place
    PANEL(PRIM_FT4, 192, 171, 314, 145, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Fourth place
    PANEL(PRIM_FT4, 192, 201, 314, 175, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Fifth place
    PANEL(PRIM_FT4, 192, 231, 314, 205, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Sixth place
    PANEL(PRIM_FT4, 6, 231, 180, 152, 0, 78, 173, 0, getClut(320, 489), PANEL_PAGE(1, 320)), // Prizes
    // Class B
    PANEL(PRIM_FT4_SEMI, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(0, 320)), // Heading
    PANEL(PRIM_FT4_SEMI, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(0, 320)), // Upper right
    PANEL(PRIM_FT4_SEMI, 186, 75, 314, 49, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(0, 320)), // First place
    PANEL(PRIM_FT4_SEMI, 186, 108, 314, 82, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(0, 320)), // Second place
    PANEL(PRIM_FT4_SEMI, 192, 141, 314, 115, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(0, 320)), // Third place
    PANEL(PRIM_FT4_SEMI, 192, 171, 314, 145, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(0, 320)), // Fourth place
    PANEL(PRIM_FT4_SEMI, 192, 201, 314, 175, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(0, 320)), // Fifth place
    PANEL(PRIM_FT4_SEMI, 192, 231, 314, 205, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(0, 320)), // Sixth place
    PANEL(PRIM_FT4_SEMI, 6, 231, 180, 152, 0, 79, 173, 0, getClut(320, 489), PANEL_PAGE(0, 320)), // Prizes
    // Class A
    PANEL(PRIM_FT4_SEMI, 6, 37, 238, 3, 0, 209, 231, 178, getClut(320, 489), PANEL_PAGE(0, 320)), // Heading
    PANEL(PRIM_FT4_SEMI, 238, 37, 314, 3, 124, 109, 197, 78, getClut(320, 489), PANEL_PAGE(0, 320)), // Upper right
    PANEL(PRIM_FT4_SEMI, 186, 75, 314, 49, 124, 133, 251, 110, getClut(320, 488), PANEL_PAGE(0, 320)), // First place
    PANEL(PRIM_FT4_SEMI, 186, 108, 314, 82, 124, 133, 251, 110, getClut(320, 488), PANEL_PAGE(0, 320)), // Second place
    PANEL(PRIM_FT4_SEMI, 192, 141, 314, 115, 124, 157, 243, 134, getClut(320, 488), PANEL_PAGE(0, 320)), // Third place
    PANEL(PRIM_FT4_SEMI, 192, 171, 314, 145, 124, 157, 243, 134, getClut(320, 488), PANEL_PAGE(0, 320)), // Fourth place
    PANEL(PRIM_FT4_SEMI, 192, 201, 314, 175, 124, 157, 243, 134, getClut(320, 488), PANEL_PAGE(0, 320)), // Fifth place
    PANEL(PRIM_FT4_SEMI, 192, 231, 314, 205, 124, 157, 243, 134, getClut(320, 488), PANEL_PAGE(0, 320)), // Sixth place
    PANEL(PRIM_FT4_SEMI, 6, 231, 180, 152, 0, 77, 171, 0, getClut(320, 489), PANEL_PAGE(0, 320)), // Prizes
    // Class S
    PANEL(PRIM_FT4, 6, 37, 238, 3, 0, 221, 231, 188, getClut(320, 489), PANEL_PAGE(1, 320)), // Heading
    PANEL(PRIM_FT4, 238, 37, 314, 3, 124, 113, 199, 80, getClut(320, 489), PANEL_PAGE(1, 320)), // Upper right
    PANEL(PRIM_FT4, 186, 75, 314, 49, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(1, 320)), // First place
    PANEL(PRIM_FT4, 186, 108, 314, 82, 124, 139, 251, 114, getClut(320, 488), PANEL_PAGE(1, 320)), // Second place
    PANEL(PRIM_FT4, 192, 141, 314, 115, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Third place
    PANEL(PRIM_FT4, 192, 171, 314, 145, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Fourth place
    PANEL(PRIM_FT4, 192, 201, 314, 175, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Fifth place
    PANEL(PRIM_FT4, 192, 231, 314, 205, 124, 165, 245, 140, getClut(320, 488), PANEL_PAGE(1, 320)), // Sixth place
    PANEL(PRIM_FT4, 6, 231, 180, 152, 0, 79, 171, 0, getClut(320, 489), PANEL_PAGE(1, 320)), // Prizes
};

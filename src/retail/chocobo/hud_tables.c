#include "chocobo_retail.h"

// The markers of the racers on the map of the course.
CVECTOR g_ChocoboMarkerColors[NUM_CHOCOBO] = {
    {0, 255, 0, 0},
    {0, 255, 255, 0},
    {255, 128, 128, 0},
    {255, 0, 0, 0},
    {0, 0, 255, 0},
    {255, 255, 255, 0},
};

// The marker of the player by the colour of the bird.
CVECTOR g_ChocoboPlayerMarkerColors[NUM_CHOCOBO_COLORS] = {
    {255, 255, 0, 0}, // Yellow
    {0, 255, 0, 0}, // Green
    {0, 0, 255, 0}, // Blue
    {128, 128, 128, 0}, // Black
    {255, 255, 60, 0}, // Gold
};

// No code of any release reads this word, so the type is a guess. It stands behind g_ChocoboPlayerMarkerColors and
// could be a sixth colour of that table.
s32 g_ChocoboUnusedWord = 0;

// Texture columns of 32 pixels for g_ChocoboFaceSprites: by the animation of a running racer...
#ifdef CHOCOBO_TRANSLATED
s32 g_ChocoboMoodFrames[NUM_CHOCOBO_ANIMS] = {0, 2, 3, 0, 0, 1};
#else
s32 g_ChocoboMoodFrames[NUM_CHOCOBO_ANIMS] = {5, 2, 3, 0, 0, 1};
#endif
// ... and by the place of one that has finished.
s32 g_ChocoboFinishFrames[NUM_CHOCOBO] = {3, 4, 0, 0, 0, 1};

// The 1st- and 2nd-place crowns that blink over the numbers and faces of the first two racers when the second one has
// finished. From then on Start ends the race.
SPRT g_ChocoboTopTwoSprites[2] = {
    CHOCOBO_SPRITE(PRIM_SPRT, 15, 26, 0, 199, getClut(624, 243), 24, 24),
    CHOCOBO_SPRITE(PRIM_SPRT, 53, 34, 24, 199, getClut(624, 244), 24, 24),
};

// The two signs of the control mode, see ChocoboDrawHud. They stand below each other in the texture.
#define CONTROL_SIGN_TPAGE (512 / 64) // 4-bit, abr=0, x=512, y=0
#define CONTROL_SIGN(top, clut)                                                                                        \
    {PACKET_TAG(9), 0x80, 0x80, 0x80, PRIM_FT4, 248, 170, 0, top, clut, 312, 170, 64, top, CONTROL_SIGN_TPAGE,               \
     248, 226, 0, (top) + 56, 0, 312, 226, 64, (top) + 56, 0}

POLY_FT4 g_ChocoboAutoModeSign = CONTROL_SIGN(0, getClut(512, 128));
POLY_FT4 g_ChocoboManualModeSign = CONTROL_SIGN(64, getClut(512, 129));

// The screen lines of the first to the last racer in the running order.
s32 g_ChocoboPlaceY[NUM_CHOCOBO] = {18, 26, 34, 34, 34, 34};

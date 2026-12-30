//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include "chocobo_retail.h"

enum ChocoboSpecialClut {
    CHOCOBO_CLUT_BLACK = 0,
    CHOCOBO_CLUT_BLUE = 1,
    CHOCOBO_CLUT_GREEN = 2,
    CHOCOBO_CLUT_YELLOW = 3
};

// Loads the palettes of the faces in the HUD: the usual one of each bird, or the colour of the player's bird and the
// black one of the special rival. The markers of these two get the matching colours.
void ChocoboLoadRacerPalettes(void) {
    RECT rect = {624, 250, 16, NUM_CHOCOBO};
    u32 colors[NUM_CHOCOBO * CHOCOBO_CLUT_WORDS];
    u32* palette;
    u32 i;

    for (i = 0; i < LEN(colors); i++) {
        colors[i] = g_ChocoboDefaultCluts[i];
    }
    if (g_ChocoboPlayerRacing) {
        // The faces of yellow and gold birds are the same.
        switch (Savemap.memory_bank_3[CHOCOBO_VAR_COLOR]) {
        case CHOCOBO_GREEN:
            palette = g_ChocoboSpecialCluts[CHOCOBO_CLUT_GREEN];
            break;
        case CHOCOBO_BLUE:
            palette = g_ChocoboSpecialCluts[CHOCOBO_CLUT_BLUE];
            break;
        case CHOCOBO_BLACK:
            palette = g_ChocoboSpecialCluts[CHOCOBO_CLUT_BLACK];
            break;
        case CHOCOBO_YELLOW:
        case CHOCOBO_GOLD:
            palette = g_ChocoboSpecialCluts[CHOCOBO_CLUT_YELLOW];
            break;
        }
        for (i = 0; i < CHOCOBO_CLUT_WORDS; i++) {
            colors[i] = palette[i];
        }
    }
    if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL]) {
        for (i = CHOCOBO_CLUT_WORDS; i < 2 * CHOCOBO_CLUT_WORDS; i++) {
            colors[i] = g_ChocoboSpecialCluts[CHOCOBO_CLUT_BLACK][i - CHOCOBO_CLUT_WORDS];
        }
    }
    LoadImage(&rect, colors);
    if (g_ChocoboPlayerRacing) {
        g_ChocoboMarkerColors[0] = g_ChocoboPlayerMarkerColors[Savemap.memory_bank_3[CHOCOBO_VAR_COLOR]];
    }
    if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL]) {
        g_ChocoboMarkerColors[1].r = g_ChocoboMarkerColors[1].g = g_ChocoboMarkerColors[1].b = 128;
    }
}

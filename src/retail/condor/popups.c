//! PSYQ=3.3
#include "condor.h"

// The numbers that float up from a unit that was hurt or healed.
void CondorUpdatePopups(void) {
    s32 i;
    s16 timer;

    for (i = 0; i < CONDOR_POPUPS; i++) {
        if (g_CondorPopups[i].timer != 0) {
            g_CondorPopups[i].timer++;
            timer = g_CondorPopups[i].timer & 0xFFFF & ~CONDOR_POPUP_HEAL;
            if (timer == 2) {
                if (!(g_CondorPopups[i].timer & CONDOR_POPUP_HEAL)) {
                    CondorSetPanelClut(i + CONDOR_PANEL_POPUPS, 0);
                } else {
                    CondorSetPanelClut(i + CONDOR_PANEL_POPUPS, 4);
                }
            }
            if (timer >= 36) {
                g_CondorPopups[i].timer = 0;
            } else {
                g_CondorPanels[i + CONDOR_PANEL_POPUPS].x = g_CondorPopups[i].x;
                g_CondorPanels[i + CONDOR_PANEL_POPUPS].y = g_CondorPopups[i].y - (timer >> 1);
                CondorDrawPanel(i + CONDOR_PANEL_POPUPS, CONDOR_STAY, 0);
            }
        }
    }
}

// Puts the two digits of a number that floats up from a unit into the picture that is uploaded next.
void CondorInitPopupDigits(s32 slot, s32 value) {
    u32* dst;
    s32 digit;
    s32 i;

    dst = &g_CondorPopupImage[0][slot * 2];
    digit = value % 100 / 10;
    if (digit != 0 || value >= 100) {
        for (i = 0; i < 8; i++) {
            *dst = CONDOR_DIGITS[i][digit];
            dst += 32;
        }
    } else {
        for (i = 0; i < 8; i++) {
            *dst = 0;
            dst += 32;
        }
    }
    dst = &g_CondorPopupImage[0][slot * 2];
    digit = value % 10;
    for (i = 0; i < 8; i++) {
        dst[1] = CONDOR_DIGITS[i][digit];
        dst += 32;
    }
    g_CondorUploadPopups++;
}

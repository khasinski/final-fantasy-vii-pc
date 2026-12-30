//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <libetc.h>
#include "chocobo_retail.h"

#define EDITOR_ROWS 16
#define EDITOR_COUNT (4 * EDITOR_ROWS)

// Debug screen without a caller in the overlay. Shows the first 64 field variables of bank 3, which hold the settings
// of the race: left and right choose one, circle and cross change it, select returns.
void ChocoboEditFieldVariables(void) {
    RECT rect;
    s32 selected;
    s32 i;

    selected = 0;
    while (1) {
        g_ChocoboCurBuf = &g_ChocoboBuffers[0];
        ClearOTagR(g_ChocoboCurBuf->ot, 1);
        VSync(3);
        setRECT(&rect, 0, 0, 320, 480);
        ClearImage(&rect, 0, 0, 0);
        SysMenuSetOtag(g_ChocoboCurBuf->ot);
        SysMenuSetPoly(g_MenuPolyBuffers);
        for (i = 0; i < EDITOR_COUNT; i++) {
            if (selected == i) {
                SysMenuDrawDigitsWithoutLeadingZeroes((selected / EDITOR_ROWS) * 32,
                                                      (selected & (EDITOR_ROWS - 1)) * 12 + 16,
                                                      Savemap.memory_bank_3[selected], 4, TEXT_RED);
            } else {
                SysMenuDrawDigitsWithoutLeadingZeroes((i / EDITOR_ROWS) * 32, (i & (EDITOR_ROWS - 1)) * 12 + 16,
                                                      Savemap.memory_bank_3[i], 4, TEXT_WHITE);
            }
        }
        g_ChocoboButtons = InputReadPadsRaw();
        if (g_ChocoboButtons != g_ChocoboPreviousButtons) {
            if (g_ChocoboButtons & PAD_LEFT) {
                if (--selected < 0) {
                    selected = EDITOR_COUNT - 1;
                }
            }
            if (g_ChocoboButtons & PAD_RIGHT) {
                if (++selected >= EDITOR_COUNT) {
                    selected = 0;
                }
            }
            if (g_ChocoboButtons & PAD_CIRCLE) {
                Savemap.memory_bank_3[selected]++;
            }
            if (g_ChocoboButtons & PAD_CROSS) {
                Savemap.memory_bank_3[selected]--;
            }
            if (g_ChocoboButtons & PAD_SELECT) {
                return;
            }
        }
        g_ChocoboPreviousButtons = g_ChocoboButtons;
        setRECT(&rect, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, GetTPage(0, 1, MENU_TPAGE_X, MENU_TPAGE_Y), &rect);
        DrawOTag(g_ChocoboCurBuf->ot);
    }
}

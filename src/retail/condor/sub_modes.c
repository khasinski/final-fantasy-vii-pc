//! PSYQ=3.3
#include "line.h"
#include "tiles.h"

// What the game does while the battle stands still. CondorUpdateSubMode calls these.

// Leaves the picture that covered the map. It never sets its result.
s32 CondorUpdatePicture(void) {
    g_CondorPauseFlag = 1;
    if (g_CondorPadPressed & PADselect) {
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        DrawSync(0);
        VSync(0);
        SetDispMask(0);

        setRECT(&g_CondorUploadRect, CONDOR_MAP_VRAM_X, 0, 0xA0, 0xDC);
        g_CondorCamX = g_CondorSavedCamX;
        g_CondorCamY = g_CondorSavedCamY;
        LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_SAVED_PICTURE + CONDOR_PIXELS));
        DrawSync(0);

        setRECT(&g_CondorUploadRect, 0, CONDOR_MAP_CLUT_Y, 0x100, 1);
        LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_SAVED_PICTURE + CONDOR_CLUT));
        DrawSync(0);

        g_CondorSubMode = CONDOR_MODE_BATTLE;
        CondorShowMapTiles(CONDOR_MAP_CLUT_Y, CONDOR_FULL_LIGHT);

        VSync(0);
        SetDispMask(1);
        g_CondorPauseFlag = 0;
    }
    return 0;
}

static inline void CondorScrollFast(void) {
    CondorScroll(g_CondorPadHeld);
    CondorScroll(g_CondorPadHeld);
    CondorScroll(g_CondorPadHeld);
    CondorScroll(g_CondorPadHeld);
}

// Looks around the map while the game is paused. It has a result in
// its type but never sets one.
s16 CondorUpdatePause(void) {
    g_CondorPauseFlag = 1;
    if (g_CondorPadHeld & (PADLup | PADLright | PADLdown | PADLleft)) {
        CondorScrollFast();
        if (g_CondorPadHeld & PADRleft) {
            CondorScrollFast();
        }
    }
    if (g_CondorPadPressed & PADstart) {
        g_AkaoCmd.opcode = CONDOR_SOUND_CHANNEL4;
        g_AkaoCmd.params[0] = CONDOR_PAN_MIDDLE;
        g_AkaoCmd.params[1] = CONDOR_SOUND_OK;
        AkaoExec();
        if (g_CondorStageId != g_CondorPauseStage) { // never: nothing changes the stage in a pause
            g_CondorResult = CONDOR_RESTART;
            return 0;
        }
        g_CondorSubMode = CONDOR_MODE_BATTLE;
        g_CondorPauseFlag = 0;
        g_CondorLight = g_CondorPauseLight;
        if (g_CondorLight == CONDOR_LIGHT_FULL) {
            CondorChangeLight(CONDOR_LIGHT_FULL);
        } else {
            CondorDarkenMap();
        }
        CondorUpdateUnitCounts();
        CondorClearSelection();
        g_CondorCursorMoved = 1;
        g_CondorCursor.x = g_CondorPauseX + g_CondorCamX;
        g_CondorCursor.y = g_CondorPauseY + g_CondorCamY;
    }
    return 0;
}

static inline void CondorGoOnPlacing(void) {
    CondorPlayMenuSound(CONDOR_SOUND_BACK);
    CondorChangeLight(CONDOR_LIGHT_FULL);
    g_CondorSubMode = CONDOR_MODE_BATTLE;
    g_CondorPauseFlag = 0;
    g_CondorUploadTextId = CONDOR_TEXT_PLACING;
}

// Asks whether to start the battle: the finger is at yes for 0 and at no for 16.
void CondorUpdateConfirmMenu(void) {
    if (g_CondorPadPressed & PADRright) {
        if (g_CondorFingerY == 0) {
            CondorPlayMenuSound(CONDOR_SOUND_OK);
            g_CondorResult = CONDOR_START_BATTLE;
        } else {
            CondorGoOnPlacing();
        }
    }

    if (g_CondorPadPressed & PADRdown) {
        CondorGoOnPlacing();
    }

    if (g_CondorPadPressed & PADLup) {
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        g_CondorFingerY -= 16;
        if (g_CondorFingerY < 0) {
            g_CondorFingerY = 16;
        }
    }

    if (g_CondorPadPressed & PADLdown) {
        CondorPlayMenuSound(CONDOR_SOUND_OK);
        g_CondorFingerY += 16;
        if (g_CondorFingerY > 16) {
            g_CondorFingerY = 0;
        }
    }

    g_CondorPanels[CONDOR_PANEL_MENU_ARROW].y = g_CondorCamY + (s16)(g_CondorFingerY + 76);
}

// When the cursor has arrived, goes on with the notice, or after a cancelled order opens the menu of the unit again.
s16 CondorMoveCursorToUnit(void) {
    s32 i;

    CondorSpeedUpCursor();
    for (i = 0; i < g_CondorCursorSpeed; i++) {
        CondorStepAutoCursor();
        if (g_CondorSubMode == CONDOR_MODE_BATTLE) {
            g_CondorCurUnit = g_CondorNextCurUnit;
            CondorSetupCommands();
            CondorDrawUnitHpText();
            if (g_CondorNotice == 0) {
                g_CondorCurUnit = -1;
                g_CondorCursorMoved = 1;
                g_CondorCurUnit = CondorFindUnitsAt(&g_CondorCursor);
                CondorOpenCommands();
            } else if (g_CondorNotice == CONDOR_NOTICE_FIGHT) {
                g_CondorSubMode = CONDOR_MODE_DUEL;
                g_CondorUnits[g_CondorFocusUnit].duelStep = CONDOR_DUEL_START;
                g_CondorUiState = CONDOR_UI_MAP;
            } else {
                g_CondorSubMode = CONDOR_MODE_BATTLE;
                g_CondorNotice = 0;
                g_CondorPauseFlag = 0;
                g_CondorUiState = CONDOR_UI_COMMANDS;
            }
            return 0;
        }
    }
    return 0;
}

// Brings the cursor back from the goal of an order.
s16 CondorMoveCursorFromGoal(void) {
    s32 i;

    if (g_CondorMessageTimer != 0) {
        g_CondorPanels[CONDOR_PANEL_ORDER_SENT].x = -8;
        g_CondorPanels[CONDOR_PANEL_ORDER_SENT].y = -32 - (g_CondorMessageTimer >> 2) % 3;
    } else {
        CondorSpeedUpCursor();
        for (i = 0; i < g_CondorCursorSpeed; i++) {
            if (g_CondorOrderType == CONDOR_ORDER_STAY) {
                g_CondorSubMode = CONDOR_MODE_BATTLE;
            } else {
                CondorStepAutoCursor();
            }
            if (g_CondorSubMode == CONDOR_MODE_BATTLE) {
                CondorChangeLight(CONDOR_LIGHT_FULL);
                g_CondorPauseFlag = 0;
                g_CondorCurUnit = -1;
                g_CondorCursorMoved = 1;
                g_CondorCurUnit = CondorFindUnitsAt(&g_CondorCursor);
                CondorDrawUnitHpText();
                return 0;
            }
        }
    }
    return 0;
}

// The map gets light, the banner of a battle goes up and the view goes down the map. It has a result in its type but
// never sets one.
s16 CondorUpdateStageIntro(void) {
    s32 i;

    g_CondorPauseFlag = 1;
    if (g_CondorIntroStep == 0) {
        if (g_CondorMapLight < CONDOR_FULL_LIGHT) {
            for (i = 0; i < CONDOR_TILES; i++) {
                setRGB0(&g_CondorBuffers[g_CondorBufIdx].tiles[i], g_CondorMapLight, g_CondorMapLight,
                        g_CondorMapLight);
            }
            g_CondorMapLight += 2;
        } else {
            g_CondorMapLight = CONDOR_FULL_LIGHT;
            if (g_CondorBuffers[0].tiles[0].clut == g_CondorBuffers[1].tiles[0].clut) {
                CondorChangeLight(CONDOR_LIGHT_FULL);
                g_CondorIntroStep++;
            }
        }
    } else if (g_CondorIntroStep == 1) {
        if (g_CondorBattleState == CONDOR_BATTLE_PLACING || (g_CondorBannerY -= 2) == -24) {
            g_CondorIntroStep++;
        }
    } else {
        CondorMovePoint(PADLdown, &g_CondorCursor);
        CondorMovePoint(PADLdown, &g_CondorCursor);
        CondorMovePoint(PADLdown, &g_CondorCursor);
        if (g_CondorCamY >= 0x148) {
            g_CondorSubMode = CONDOR_MODE_BATTLE;
            g_CondorPauseFlag = 0;
        }
    }
    return 0;
}

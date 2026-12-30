//! PSYQ=3.3
#include "panel.h"

// The panel of the chosen unit, whose three lights are the lowest bits of its actionFlags.
void CondorDrawUnitPanel(s16 x, s16 y) {
    u16 lights;

    lights = 0xFFFF - g_CondorUnits[g_CondorCurUnit].actionFlags;
    CondorDrawPanel(CONDOR_PANEL_UNIT_NAME, x, y + 2);
    CondorDrawPanel(CONDOR_PANEL_UNIT_HP, x + 10, y + 21);
    CondorSetPanelClut(CONDOR_PANEL_LIGHT_MOVES, lights & 1);
    CondorDrawPanel(CONDOR_PANEL_LIGHT_MOVES, x, y + 32);
    lights >>= 1;
    CondorSetPanelClut(CONDOR_PANEL_LIGHT_FIGHTS, lights & 1);
    CondorDrawPanel(CONDOR_PANEL_LIGHT_FIGHTS, x + 16, y + 32);
    lights >>= 1;
    CondorSetPanelClut(CONDOR_PANEL_LIGHT_HEALS, lights & 1);
    CondorDrawPanel(CONDOR_PANEL_LIGHT_HEALS, x + 32, y + 32);
    CondorSetPanelClut(CONDOR_PANEL_UNIT_FRAME, g_CondorPanelColor + 2);
    CondorDrawPanel(CONDOR_PANEL_UNIT_FRAME, x, y);
}

// The unit and the list of what it can do, up to three lines with the finger at one of them.
s32 CondorDrawCommands(void) {
    if (g_CondorCmdCount == 0) {
        CondorDrawUnitPanel(-40, 16);
        return 0;
    }
    CondorDrawPanel(CONDOR_PANEL_MENU_ARROW, g_CondorFingerX + 56, g_CondorFingerY + 16);
    CondorDrawUnitPanel(-40, 16);
    CondorSetPanelImage(CONDOR_PANEL_COMMAND0, 0xC0, g_CondorCmd0 * 16);
    CondorDrawPanel(CONDOR_PANEL_COMMAND0, 64, 16);
    CondorSetPanelClut(CONDOR_PANEL_COMMAND0_FRAME, g_CondorPanelColor + 2);
    CondorDrawPanel(CONDOR_PANEL_COMMAND0_FRAME, 56, 16);
    if (g_CondorCmdCount == 1) {
        return 0;
    }
    CondorSetPanelImage(CONDOR_PANEL_COMMAND1, 0xC0, g_CondorCmd1 * 16);
    CondorDrawPanel(CONDOR_PANEL_COMMAND1, 64, 32);
    CondorSetPanelClut(CONDOR_PANEL_COMMAND1_FRAME, g_CondorPanelColor + 2);
    CondorDrawPanel(CONDOR_PANEL_COMMAND1_FRAME, 56, 32);
    if (g_CondorCmdCount == 2) {
        return 0;
    }
    CondorSetPanelImage(CONDOR_PANEL_COMMAND2, 0xC0, g_CondorCmd2 * 16);
    CondorDrawPanel(CONDOR_PANEL_COMMAND2, 64, 48);
    CondorSetPanelClut(CONDOR_PANEL_COMMAND2_FRAME, g_CondorPanelColor + 2);
    CondorDrawPanel(CONDOR_PANEL_COMMAND2_FRAME, 56, 48);
    return 0;
}

static inline void CondorAddOffset(OT_TYPE* ot, CondorOffset* offset) {
    SetDrawOffset(&offset->prim, offset->pos);
    AddPrim(ot, &offset->prim);
}

// What is drawn from here on moves with the map.
static inline void CondorAddMapOffset(s32 depth, s32 slot, u16 x, u16 y) {
    x = -(g_CondorDrawnCamX + x);
    g_CondorDrawBuf->offsets[slot].pos[0] = x;
    g_CondorDrawBuf->offsets[slot].pos[1] = y - g_CondorDrawnCamY + g_CondorScreenY;
    CondorAddOffset(&g_CondorDrawBuf->ot[depth], &g_CondorDrawBuf->offsets[slot]);
}

// The same as CondorDrawScreenPanel without a call.
#define CONDOR_PUT_PANEL(id, px, py)                                                               \
    g_CondorPanels[id].x = g_CondorCamX + (px);                                                    \
    g_CondorPanels[id].y = (py) + g_CondorCamY;                                                    \
    CondorDrawPanel(id, CONDOR_STAY, CONDOR_STAY)

// Draws one frame. The things on the map are drawn around the middle of the view.
// Both arms of the panels draw the HUD themselves: a shared call after them changes how the compiler joins the copies.
void CondorDrawScene(void) {
    CondorExplosion* explosion;
    POLY_FT4* poly;
    s16 i;

    CondorHideMark(CONDOR_ARROW);
    CondorHideMark(CONDOR_PATH_MARK);
    CondorHideMark(CONDOR_LANDING_MARK);
    if (g_CondorBufIdx == 0) {
        g_CondorScreenY = 0xF8;
    } else {
        g_CondorScreenY = 8;
    }

    // Finds a place for the menu beside the cursor, and then puts it in the upper right corner all the same.
    g_CondorMenuPlace.x = g_CondorCursor.x;
    g_CondorMenuPlace.y = g_CondorCursor.y;
    if (g_CondorCursor.x - g_CondorCamX < 40) {
        g_CondorMenuPlace.x = g_CondorCamX + 40;
    }
    if (g_CondorMenuPlace.x - g_CondorCamX > 200) {
        g_CondorMenuPlace.x = g_CondorCamX + 200;
    }
    if (g_CondorCursor.y - g_CondorCamY >= 160) {
        g_CondorMenuPlace.y = g_CondorCursor.y - 112;
    }
    g_CondorMenuPlace.x = g_CondorCamX + 198;
    g_CondorMenuPlace.y = g_CondorCamY - 14;

    if (g_CondorWarningTimer >= 16) {
        g_CondorWarningTimer = -1;
    }
    g_CondorWarningTimer++;
    if (g_CondorMessageTimer != 0) {
        g_CondorMessageTimer--;
        CondorDrawPanel(CONDOR_PANEL_ORDER_SENT, CONDOR_STAY, CONDOR_STAY);
    }

    switch (g_CondorSubMode) {
    case CONDOR_MODE_DEFEAT:
        if (g_CondorBannerY == 64) {
            CondorDrawButtonPrompt(79);
        }
        CondorDrawBanner(g_CondorBannerY);
        break;
    case CONDOR_MODE_INTRO:
        if (g_CondorBattleState != CONDOR_BATTLE_PLACING) {
            CondorDrawBanner(g_CondorBannerY);
        }
        break;
    case CONDOR_MODE_VICTORY:
        CondorDrawBanner(g_CondorBannerY);
        break;
    }

    if (g_CondorSubMode == CONDOR_MODE_PAUSE) {
        if (g_CondorAnimTick & 0x20) {
            CONDOR_PUT_PANEL(CONDOR_PANEL_PAUSE, 0x88, 0x68);
        }
        CondorDrawHud();
    } else {
        CondorSetPanelImage(CONDOR_PANEL_CURSOR, 0x20, 0x30);
        switch (g_CondorUiState) {
        case CONDOR_UI_NONE:
            break;
        case CONDOR_UI_MAP:
            if (g_CondorOutcome != 0 || g_CondorSubMode == CONDOR_MODE_CONFIRM ||
                g_CondorSubMode == CONDOR_MODE_PICTURE) {
                break;
            }
            if (g_CondorCurUnit != -1) {
                if (g_CondorUnits[g_CondorCurUnit].flags == 0 || g_CondorUnits[g_CondorCurUnit].deadTimer != 0) {
                    g_CondorCurUnit = -1;
                    break;
                }
                if (g_CondorNotice != 0) {
                    break;
                }
                CondorPickPanelColor();
                CondorDrawUnitPanel(-40, 16);
                CondorPlaceArrows();
            } else if (g_CondorSubMode == CONDOR_MODE_DUEL || g_CondorSubMode == CONDOR_MODE_DUEL_BACK) {
                CondorPlaceArrows();
            } else {
                if (g_CondorCanPlace == 0) {
                    g_CondorPanels[CONDOR_PANEL_FORBIDDEN].offset = &g_CondorCursor.x;
                    CondorDrawPanel(CONDOR_PANEL_FORBIDDEN, -4, -32);
                }
                CondorDrawPanel(CONDOR_PANEL_CURSOR, -4, -32);
            }
            break;
        case CONDOR_UI_COMMANDS:
            if (g_CondorOutcome == 0) {
                CondorPickPanelColor();
                CondorPlaceArrows();
                CondorDrawCommands();
            }
            break;
        case CONDOR_UI_GOAL:
            if (g_CondorSubMode != CONDOR_MODE_CHOICE) {
                if (g_CondorCanPlace == 0) {
                    g_CondorPanels[CONDOR_PANEL_FORBIDDEN].offset = &g_CondorGoal.x;
                    CondorDrawPanel(CONDOR_PANEL_FORBIDDEN, -4, -32);
                }
                CondorSetPanelImage(CONDOR_PANEL_ORDER, 0x90, g_CondorOrderType * 16);
                CondorDrawPanel(CONDOR_PANEL_ORDER, 14, -32);
                CondorDrawPanel(CONDOR_PANEL_GOAL, -4, -32);
            } else if (g_CondorCurUnit != -1) {
                CondorPickPanelColor();
                CondorDrawUnitPanel(-40, 16);
                CondorPlaceArrows();
            }
            break;
        }
        CondorDrawHud();
    }
    CondorUpdatePopups();
    CondorDrawDeployLine();

    g_CondorDrawnCamX = g_CondorCamX;
    g_CondorDrawnCamY = g_CondorCamY;
    switch (g_CondorDebugMode) {
    case 0:
    case 1:
        CondorDrawMap(g_CondorDrawBuf->ot);
        break;
    case 3:
        CondorDrawMap(g_CondorDrawBuf->ot);
        // fall through
    case 2:
        CondorDrawNavDebug(&g_CondorDrawBuf->ot[CONDOR_OT_SIZE - 2], g_CondorBufIdx);
        break;
    }
    CondorAddMapOffset(2, 4, -CONDOR_VIEW_X, CONDOR_VIEW_Y);
    CondorDrawUnits(g_CondorDrawBuf->ot, g_CondorBufIdx);
    g_CondorRingDepth = 0;
    CondorDrawRing(g_CondorDrawBuf->ot, g_CondorBufIdx);
    g_CondorDrawBuf->offsets[0].pos[0] = 0;
    g_CondorDrawBuf->offsets[0].pos[1] = g_CondorScreenY;
    CondorAddOffset(&g_CondorDrawBuf->ot[CONDOR_OT_SIZE - 1], &g_CondorDrawBuf->offsets[0]);
    CondorAddMapOffset(CONDOR_OT_SIZE - 2, 1, -CONDOR_VIEW_X, CONDOR_VIEW_Y);
    CondorAddMapOffset(2, 2, -CONDOR_VIEW_X, CONDOR_VIEW_Y);
    g_CondorDrawBuf->offsets[3].pos[0] = 0;
    g_CondorDrawBuf->offsets[3].pos[1] = g_CondorScreenY;
    CondorAddOffset(&g_CondorDrawBuf->ot[0], &g_CondorDrawBuf->offsets[3]);
    g_CondorDrawBuf->offsets[5].pos[0] = 0;
    g_CondorDrawBuf->offsets[5].pos[1] = g_CondorScreenY - 8;
    CondorAddOffset(&g_CondorDrawBuf->ot[g_CondorRingDepth + 32], &g_CondorDrawBuf->offsets[5]);
    explosion = g_CondorExplosions;
    poly = g_CondorDrawBuf->explosionPolys;
    for (i = 0; i < CONDOR_EXPLOSIONS; explosion++, i++, poly++) {
        if (explosion->step != CONDOR_NO_EXPLOSION) {
            if (explosion->unitClass == CONDOR_CATAPULT) {
                CondorDrawSmallExplosion(poly, explosion);
            } else {
                CondorDrawExplosion(poly, explosion);
            }
        }
    }
}

// The banner over the battle and its frame.
void CondorDrawBanner(s16 end) {
    g_CondorBannerEnd = end;
    g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].x = g_CondorCamX + 0x20;
    g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].y = g_CondorCamY + g_CondorBannerY - 8;
    g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].x = g_CondorCamX + 0x20;
    g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].y = g_CondorCamY + g_CondorBannerY + 6;
    g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].w = 16;
    g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].w = 16;
    g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].h = 2;
    g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].h = 1;
    CondorSetPanelImage(CONDOR_PANEL_BANNER_FRAME, 0, 0x88);
    CondorSetPanelImage(CONDOR_PANEL_BANNER_TEXT, 0, 0xE0);
    CondorDrawPanel(CONDOR_PANEL_BANNER_TEXT, CONDOR_STAY, CONDOR_STAY);
    CondorDrawPanel(CONDOR_PANEL_BANNER_FRAME, CONDOR_STAY, CONDOR_STAY);
}

void CondorDrawScreenPanelY(s16 id, s16 y) {
    g_CondorPanels[id].y = g_CondorCamY + y;
    CondorDrawPanel(id, CONDOR_STAY, CONDOR_STAY);
}

// Draws a panel at a place of the screen, whatever part of the map it shows.
void CondorDrawScreenPanel(s16 id, s16 x, s16 y) {
    g_CondorPanels[id].x = g_CondorCamX + x;
    g_CondorPanels[id].y = g_CondorCamY + y;
    CondorDrawPanel(id, CONDOR_STAY, CONDOR_STAY);
}

// The two PS1 button icons (Circle and Cross), which take turns.
void CondorDrawButtonPrompt(s32 y) {
    if ((g_CondorAnimTick >> 4) & 1) {
        CondorSetPanelImage(CONDOR_PANEL_BTN_CIRCLE, 0xF0, 0xA8);
    } else {
        CondorSetPanelImage(CONDOR_PANEL_BTN_CIRCLE, 0xF0, 0xB8);
    }
    if ((g_CondorAnimTick >> 4) & 1) {
        CondorSetPanelImage(CONDOR_PANEL_BTN_CROSS, 0xE0, 0xB8);
    } else {
        CondorSetPanelImage(CONDOR_PANEL_BTN_CROSS, 0xE0, 0xA8);
    }
    CONDOR_PUT_PANEL(CONDOR_PANEL_BTN_CIRCLE, 0x88, y);
    CONDOR_PUT_PANEL(CONDOR_PANEL_BTN_CROSS, 0x98, y);
}

// One of the pieces between the ends of the gauge, when the gauge is that high.
static inline void CondorDrawGaugePart(s16 id, s16 height) {
    if (height >= 16) {
        CondorDrawScreenPanelY(id, 179 - height);
    }
}

// Draws the marks for the speed of the battle, with as many of them lit.
static inline void CondorDrawSpeed(void) {
    if (g_CondorSpeedStep >= 2) {
        CondorSetPanelClut(CONDOR_PANEL_SPEED2, 0);
    } else {
        CondorSetPanelClut(CONDOR_PANEL_SPEED2, 2);
    }
    if (g_CondorSpeedStep >= 3) {
        CondorSetPanelClut(CONDOR_PANEL_SPEED3, 0);
    } else {
        CondorSetPanelClut(CONDOR_PANEL_SPEED3, 2);
    }
    if (g_CondorSpeedStep >= 4) {
        CondorSetPanelClut(CONDOR_PANEL_SPEED4, 0);
    } else {
        CondorSetPanelClut(CONDOR_PANEL_SPEED4, 2);
    }
#ifndef CONDOR_WIDE_TEXT
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED_WORD_UP, 280, 136);
#endif
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED1, 288, 176);
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED2, 288, 168);
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED3, 288, 160);
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED4, 288, 152);
#ifdef CONDOR_WIDE_TEXT
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED_WORD_UP, 272, 136);
#ifdef RETAIL_PAL_DE
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED_WORD_DOWN, 272, 184);
#else
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED_WORD_DOWN, 288, 184);
#endif
#else
    CondorDrawScreenPanel(CONDOR_PANEL_SPEED_WORD_DOWN, 280, 184);
#endif
}

// Draws what lies over the map: the gauge of how far the enemy has got, the speed, and what belongs to a notice, to the
// ring or to the placing of soldiers.
void CondorDrawHud(void) {
    s16 height;

    if (g_CondorBattleState != CONDOR_BATTLE_PLACING && g_CondorSubMode != CONDOR_MODE_PICTURE) {
        if (g_CondorEnemyAdvance >= CONDOR_GAUGE_WARNING && g_CondorOutcome == 0 && g_CondorWarningTimer & 8) {
            if ((g_CondorWarningTimer & 7) == 0) {
                g_AkaoCmd.opcode = CONDOR_SOUND_CHANNEL1;
                g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;
                g_CondorSoundId = CONDOR_SOUND_WARNING;
                AkaoExec();
            }
            CONDOR_PUT_PANEL(CONDOR_PANEL_WARNING, 12, 83);
        }
        CONDOR_PUT_PANEL(CONDOR_PANEL_GAUGE, 12, 80);
        CONDOR_PUT_PANEL(CONDOR_PANEL_ALLY_COUNT, 16, 66);
        CONDOR_PUT_PANEL(CONDOR_PANEL_ENEMY_COUNT, 16, 181);

        g_CondorPanels[CONDOR_PANEL_GAUGE_FOOT].x = g_CondorCamX + 12;
        g_CondorPanels[CONDOR_PANEL_GAUGE_PART0].x = g_CondorCamX + 12;
        g_CondorPanels[CONDOR_PANEL_GAUGE_PART1].x = g_CondorCamX + 12;
        g_CondorPanels[CONDOR_PANEL_GAUGE_PART2].x = g_CondorCamX + 12;
        g_CondorPanels[CONDOR_PANEL_GAUGE_PART3].x = g_CondorCamX + 12;
        g_CondorPanels[CONDOR_PANEL_GAUGE_TOP].x = g_CondorCamX + 12;
        height = g_CondorEnemyAdvance;
        if (height >= 16) {
            CondorSetPanelImage(CONDOR_PANEL_GAUGE_FOOT, 0x10, 0x20);
            CondorDrawScreenPanelY(CONDOR_PANEL_GAUGE_FOOT, 163);
            CondorSetPanelImage(CONDOR_PANEL_GAUGE_TOP, 0x10, 0x10);
            CondorDrawScreenPanelY(CONDOR_PANEL_GAUGE_TOP, 179 - height);
        } else {
            if (height >= 2) {
                CondorSetPanelImage(CONDOR_PANEL_GAUGE_FOOT, 0x10, 0x2F);
                CondorDrawScreenPanelY(CONDOR_PANEL_GAUGE_FOOT, 178);
            }
            CondorSetPanelImage(CONDOR_PANEL_GAUGE_TOP, 0x10, height);
            CondorDrawScreenPanelY(CONDOR_PANEL_GAUGE_TOP, 163);
        }
        height -= 16;
        CondorDrawGaugePart(CONDOR_PANEL_GAUGE_PART0, height);
        CondorDrawGaugePart(CONDOR_PANEL_GAUGE_PART1, height - 16);
        CondorDrawGaugePart(CONDOR_PANEL_GAUGE_PART2, height - 32);
        CondorDrawGaugePart(CONDOR_PANEL_GAUGE_PART3, height - 48);

        CondorDrawSpeed();
    }

    // The notice about a unit, which goes away by itself after 8 seconds.
    if (g_CondorNotice != 0) {
        if (g_CondorPauseFlag == 0) {
            g_CondorPauseFlag++;
            CondorDarkenMap();
        }
        if (g_CondorSubMode != CONDOR_MODE_NOTICE) {
            CondorDrawButtonPrompt(63);
        }
        g_CondorPanels[CONDOR_PANEL_NOTICE_FRAME].x = g_CondorCamX + 32;
        g_CondorPanels[CONDOR_PANEL_NOTICE_FRAME].y = g_CondorCamY + g_CondorBannerY - 24;
        g_CondorPanels[CONDOR_PANEL_NAME].x = g_CondorCamX + 32;
        g_CondorPanels[CONDOR_PANEL_NAME].y = g_CondorCamY + g_CondorBannerY - 21;
        CondorDrawPanel(CONDOR_PANEL_NAME, CONDOR_STAY, CONDOR_STAY);
        CondorDrawPanel(CONDOR_PANEL_NOTICE_FRAME, CONDOR_STAY, CONDOR_STAY);
        CondorDrawBanner(48);
        g_CondorIntroStep++;
        if (g_CondorIntroStep >= 480) {
            CondorChangeLight(CONDOR_LIGHT_FULL);
            g_CondorNotice = 0;
            g_CondorPauseFlag = 0;
            CondorUploadName(g_CondorUnits[g_CondorCurUnit].type, g_CondorCurUnit);
        }
    }

    // The money with the panels of the banner, and what the kind in front of the ring is like.
    if (g_CondorSubMode == CONDOR_MODE_RING) {
        g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].x = g_CondorCamX + 104;
        g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].y = g_CondorCamY + 16;
        g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].w = 7;
        g_CondorPanels[CONDOR_PANEL_BANNER_FRAME].h = 2;
        g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].x = g_CondorCamX + 136;
        g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].y = g_CondorCamY + 21;
        g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].w = 5;
        g_CondorPanels[CONDOR_PANEL_BANNER_TEXT].h = 2;
        CondorSetPanelImage(CONDOR_PANEL_BANNER_FRAME, 0, 0xC8);
        CondorSetPanelImage(CONDOR_PANEL_BANNER_TEXT, 0x80, 0xC0);
        CondorDrawPanel(CONDOR_PANEL_BANNER_TEXT, CONDOR_STAY, CONDOR_STAY);
        CondorDrawPanel(CONDOR_PANEL_BANNER_FRAME, CONDOR_STAY, CONDOR_STAY);
        CONDOR_PUT_PANEL(CONDOR_PANEL_NAME, 64, 141);
        g_CondorPanels[CONDOR_PANEL_INFO_HP].x = g_CondorCamX - g_CondorHpTextX + 132;
        g_CondorPanels[CONDOR_PANEL_INFO_HP].y = g_CondorCamY + 159;
        CondorDrawPanel(CONDOR_PANEL_INFO_HP, CONDOR_STAY, CONDOR_STAY);
        g_CondorPanels[CONDOR_PANEL_INFO_ATTACK].x = g_CondorCamX - g_CondorAttackTextX + 136;
        g_CondorPanels[CONDOR_PANEL_INFO_ATTACK].y = g_CondorCamY + 172;
        CondorDrawPanel(CONDOR_PANEL_INFO_ATTACK, CONDOR_STAY, CONDOR_STAY);
        CONDOR_PUT_PANEL(CONDOR_PANEL_INFO_RANGE, 132, 185);
        CONDOR_PUT_PANEL(CONDOR_PANEL_UNIT_DESC, 166, 170);
        CONDOR_PUT_PANEL(CONDOR_PANEL_INFO_FRAME0, 64, 136);
        CONDOR_PUT_PANEL(CONDOR_PANEL_INFO_FRAME1, 64, 168);
        height = (g_CondorAnimTick >> 3) & 3;
        if (height == 3) {
            height = 1;
        }
        CondorSetPanelImage(CONDOR_PANEL_RING_HINT, 0x60, height * 32 + 16);
        CONDOR_PUT_PANEL(CONDOR_PANEL_RING_HINT, 144, 100);
        return;
    }

    // The hint while the player places soldiers, or the question at the end of it.
    if (g_CondorBattleState == CONDOR_BATTLE_PLACING) {
        if (g_CondorSubMode == CONDOR_MODE_CONFIRM) {
            g_CondorPanels[CONDOR_PANEL_MENU_ARROW].offset = NULL;
            CondorDrawPanel(CONDOR_PANEL_MENU_ARROW, CONDOR_STAY, CONDOR_STAY);
            g_CondorPanels[CONDOR_PANEL_MENU_ARROW].offset = &g_CondorMenuPlace.x;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_YES].x = g_CondorCamX + 56;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_YES].y = g_CondorCamY + 75;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_NO].x = g_CondorCamX + 64;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_NO].y = g_CondorCamY + 89;
            CondorDrawPanel(CONDOR_PANEL_CONFIRM_YES, CONDOR_STAY, CONDOR_STAY);
            CondorDrawPanel(CONDOR_PANEL_CONFIRM_NO, CONDOR_STAY, CONDOR_STAY);
            g_CondorPanels[CONDOR_PANEL_CONFIRM_FRAME].x = g_CondorCamX + 28;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_FRAME].y = g_CondorCamY + 64;
            g_CondorPanels[CONDOR_PANEL_CONFIRM_FRAME].offset = NULL;
            CondorDrawPanel(CONDOR_PANEL_CONFIRM_FRAME, CONDOR_STAY, CONDOR_STAY);
            CondorDrawBanner(48);
            g_CondorBannerY = g_CondorBannerEnd;
        } else {
            CondorDrawButtonPrompt(192);
            // Always: the ring has returned above.
            if (g_CondorSpawnPending == 0 || g_CondorSubMode != CONDOR_MODE_RING) {
                CondorDrawBanner(176);
                g_CondorBannerY = g_CondorBannerEnd;
            }
        }
    }
}

// Page and palette of the pictures with the panels and with their frames, for CondorInitPanel
#define PANELS_TEXTURE(clut) CONDOR_PANELS_VRAM_X, 0, CONDOR_PANELS_VRAM_X, CONDOR_UI_CLUT_Y + (clut)
#define FRAMES_TEXTURE(clut) CONDOR_FRAMES_VRAM_X, 0, CONDOR_FRAMES_VRAM_X, CONDOR_UI_CLUT_Y + (clut)

// Sets up all the pictures of the screen. The ones with a pointer move along with that place.
void CondorInitPanels(void) {
    s32 i;

    g_CondorCursor.x = g_CondorCamX + 0x98;
    g_CondorCursor.y = g_CondorCamY + 0x60;
    CondorInitPanel(CONDOR_PANEL_CURSOR, 2, 2, 0, 0x30, 0, 0, PANELS_TEXTURE(6), &g_CondorCursor.x);
    CondorInitPanel(CONDOR_PANEL_UNIT_NAME, 6, 1, 0xA0, 0, 0, 0, FRAMES_TEXTURE(7), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_UNIT_HP, 6, 1, 0, 0xD0, 0, 0, PANELS_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_UNIT_FRAME, 6, 3, 0, 0, 0, 1, FRAMES_TEXTURE(2), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_FORBIDDEN, 2, 2, 0x40, 0x30, 0, 0, PANELS_TEXTURE(6), &g_CondorCursor.x);
    CondorInitPanel(CONDOR_PANEL_MENU_ARROW, 1, 1, 0xD0, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(7, 1, 1, 0, 0x30, 0, 0, PANELS_TEXTURE(6), &g_CondorGoal.x);
#ifdef CONDOR_WIDE_TEXT
    CondorInitPanel(CONDOR_PANEL_ORDER, 3, 1, 0xA0, 8, 0, 0, PANELS_TEXTURE(0), &g_CondorGoal.x);
#else
    CondorInitPanel(CONDOR_PANEL_ORDER, 2, 1, 0xA0, 8, 0, 0, PANELS_TEXTURE(0), &g_CondorGoal.x);
#endif
    CondorInitPanel(CONDOR_PANEL_ORDER_SENT, 1, 2, 0x20, 0x50, 0, 0, PANELS_TEXTURE(6), &g_CondorGoal.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND0, 3, 1, 0, 0, 0, 0, PANELS_TEXTURE(7), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND1, 3, 1, 0, 0, 0, 0, PANELS_TEXTURE(7), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND2, 3, 1, 0, 0, 0, 0, PANELS_TEXTURE(7), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND0_FRAME, 4, 1, 0x60, 0, 0, 1, FRAMES_TEXTURE(2), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND1_FRAME, 4, 1, 0x60, 0, 0, 1, FRAMES_TEXTURE(2), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_COMMAND2_FRAME, 4, 1, 0x60, 0, 0, 1, FRAMES_TEXTURE(2), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_BANNER_FRAME, 16, 2, 0, 0x88, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(CONDOR_PANEL_BANNER_TEXT, 16, 1, 0, 0xE0, 0, 0, PANELS_TEXTURE(7), NULL);
    CondorInitPanel(CONDOR_PANEL_NOTICE_FRAME, 8, 2, 0, 0x70, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(CONDOR_PANEL_NAME, 6, 1, 0xA0, 0, 0, 0, FRAMES_TEXTURE(7), NULL);
    CondorInitPanel(CONDOR_PANEL_BTN_CIRCLE, 1, 1, 0xF0, 0x70, 0, 0, FRAMES_TEXTURE(5), NULL);
    CondorInitPanel(CONDOR_PANEL_LIGHT_MOVES, 1, 1, 0x80, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_LIGHT_FIGHTS, 1, 1, 0x90, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_LIGHT_HEALS, 1, 1, 0xA0, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(25, 1, 1, 0xB0, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(26, 1, 1, 0xC0, 0x78, 0, 0, FRAMES_TEXTURE(0), &g_CondorMenuPlace.x);
    CondorInitPanel(CONDOR_PANEL_GAUGE, 1, 7, 0, 0x10, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_ALLY_COUNT, 2, 1, 0x20, 0x10, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_ENEMY_COUNT, 2, 1, 0x20, 0x20, 0, 0, PANELS_TEXTURE(0), NULL);
#ifdef CONDOR_WIDE_TEXT
    CondorInitPanel(CONDOR_PANEL_WARNING, 4, 1, 0x20, 0, 0, 0, PANELS_TEXTURE(0), NULL);
#else
    CondorInitPanel(CONDOR_PANEL_WARNING, 3, 1, 0x20, 0, 0, 0, PANELS_TEXTURE(0), NULL);
#endif
    CondorInitPanel(CONDOR_PANEL_GAUGE_FOOT, 1, 1, 0x10, 0x20, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_GAUGE_PART0, 1, 1, 0x10, 0x18, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_GAUGE_PART1, 1, 1, 0x10, 0x18, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_GAUGE_PART2, 1, 1, 0x10, 0x18, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_GAUGE_PART3, 1, 1, 0x10, 0x18, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_GAUGE_TOP, 1, 1, 0x10, 0x10, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_INFO_FRAME0, 6, 2, 0, 0xA8, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(CONDOR_PANEL_INFO_FRAME1, 6, 2, 0x60, 0xA8, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(CONDOR_PANEL_INFO_HP, 2, 1, 0x60, 0xC0, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_INFO_ATTACK, 2, 1, 0x60, 0xD0, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_INFO_RANGE, 2, 1, 0x60, 0xE0, 0, 0, PANELS_TEXTURE(0), NULL);
#ifdef CONDOR_WIDE_TEXT
    CondorInitPanel(CONDOR_PANEL_CONFIRM_YES, 3, 1, 0xA0, 0x10, 0, 0, FRAMES_TEXTURE(7), NULL);
    CondorInitPanel(CONDOR_PANEL_CONFIRM_NO, 3, 1, 0xD0, 0x10, 0, 0, FRAMES_TEXTURE(7), NULL);
#else
    CondorInitPanel(CONDOR_PANEL_CONFIRM_YES, 3, 1, 0xA0, 0, 0, 0, FRAMES_TEXTURE(7), NULL);
    CondorInitPanel(CONDOR_PANEL_CONFIRM_NO, 3, 1, 0xD0, 0, 0, 0, FRAMES_TEXTURE(7), NULL);
#endif
    CondorInitPanel(CONDOR_PANEL_PAUSE, 3, 1, 0, 0x80, 0, 0, PANELS_TEXTURE(7), NULL);
    CondorInitPanel(45, 4, 2, 0, 0x90, 0, 1, CONDOR_PANELS_VRAM_X, 0, CONDOR_PANELS_VRAM_X, 0x1F2, NULL);
    CondorInitPanel(CONDOR_PANEL_GOAL, 2, 2, 0x20, 0x50, 0, 0, PANELS_TEXTURE(6), &g_CondorGoal.x);
    CondorInitPanel(47, 6, 4, 0, 0x30, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(CONDOR_PANEL_UNIT_DESC, 5, 2, 0, 0xC0, 0, 0, PANELS_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_CONFIRM_FRAME, 6, 3, 0x60, 0x40, 0, 1, FRAMES_TEXTURE(2), NULL);
    CondorInitPanel(50, 1, 1, 0, 0xE0, 0, 0, FRAMES_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_BTN_CROSS, 1, 1, 0xE0, 0x70, 0, 0, FRAMES_TEXTURE(5), NULL);
    CondorInitPanel(CONDOR_PANEL_SPEED1, 1, 1, 0xF0, 0x78, 0, 0, FRAMES_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_SPEED2, 1, 1, 0xF0, 0x78, 0, 0, FRAMES_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_SPEED3, 1, 1, 0xF0, 0x78, 0, 0, FRAMES_TEXTURE(0), NULL);
    CondorInitPanel(CONDOR_PANEL_SPEED4, 1, 1, 0xF0, 0x78, 0, 0, FRAMES_TEXTURE(0), NULL);
#ifdef CONDOR_WIDE_TEXT
    CondorInitPanel(CONDOR_PANEL_SPEED_WORD_UP, 3, 1, 0xD0, 0x50, 0, 0, FRAMES_TEXTURE(0), NULL);
#else
    CondorInitPanel(CONDOR_PANEL_SPEED_WORD_UP, 2, 1, 0xE0, 0x50, 0, 0, FRAMES_TEXTURE(0), NULL);
#endif
#ifdef RETAIL_PAL_DE
    CondorInitPanel(CONDOR_PANEL_SPEED_WORD_DOWN, 3, 1, 0xD0, 0x60, 0, 0, FRAMES_TEXTURE(0), NULL);
#else
    CondorInitPanel(CONDOR_PANEL_SPEED_WORD_DOWN, 2, 1, 0xE0, 0x60, 0, 0, FRAMES_TEXTURE(0), NULL);
#endif
    CondorInitPanel(CONDOR_PANEL_RING_HINT, 2, 2, 0x60, 0x10, 0, 0, PANELS_TEXTURE(6), NULL);
    for (i = 0; i < CONDOR_POPUPS; i++) {
        CondorInitPanel(i + CONDOR_PANEL_POPUPS, 1, 1, i * 16, 0xB0, 0, 0, PANELS_TEXTURE(0), NULL);
    }
}

// The triangle under the current unit is shown to the programmers.
void CondorUpdateDebugTri(void) {
    if (g_CondorUiState > CONDOR_UI_NONE && g_CondorCurUnit != -1) {
        g_CondorDebugTriIdx = g_CondorUnits[g_CondorCurUnit].navTri;
    } else {
        g_CondorDebugTriIdx = -1;
    }
}

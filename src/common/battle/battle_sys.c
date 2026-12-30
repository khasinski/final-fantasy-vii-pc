//! PSYQ=3.3 CC1=2.7.2 COMM=true
// The display: the two frame buffers, the work of the VSync interrupt and the pause.
#include "battle_version.h"
#include "battle/battle_private.h"
#include <host/enhancements.h>

u16 g_BattleMenuLimitReadyMask = 0;
s32 g_BattleMenuLastDbIndex = -1;
s32 g_BattleMenuDbIndex = 0;
volatile s32 g_BattleMenuFrameCount = 0;
s32 g_BattleEventLogCount = 0;
u8 g_BattleMenuFlags[4] = {0, 0, 0, 0}; // unused
u8 g_BattleVsyncMode = 2;
#ifndef FF7_RETAIL
// Not used, probably what the assembler left behind g_BattleVsyncMode: other bytes in the retail releases
u8 g_BattleMenuColorR = 255;
u8 g_BattleMenuColorG = 255;
u8 g_BattleMenuColorB = 255;
#endif
OT_TYPE g_BattleWidgetOt[2][64];
OT_TYPE g_TargetCursorOt[2][4];
DR_ENV g_BattleWidgetDrEnv;
TILE g_BattleWidgetClearTiles[2];
s32 g_BattleEventLog[128];
DB g_Db[2];

void BattleMenuNop(void) {}

// unused
static s32 BattleAbs32(s32 value) { return value < 0 ? -value : value; }

#if defined(BATTLE_POST_JP) && !defined(RETAIL_JP_INT)
void BattleEventLogUnused(void) {}
#endif

// unused, and so is the log
static void BattleEventLogClear(void) { g_BattleEventLogCount = 0; }

// unused
static void BattleEventLogPush(s32 event) { g_BattleEventLog[g_BattleEventLogCount++] = event; }

void BattleEventLogNoop(void) {}

void BattleSetVsyncMode(s8 mode) { g_BattleVsyncMode = mode; }

int BattleFlipDoubleBuffer(void) {
    int ret;

    DrawSync(0);
    ret = VSync(g_BattleVsyncMode);
    g_CurrentDb = (g_CurrentDb == &g_Db[0]) ? &g_Db[1] : &g_Db[0];
    g_DbIndex ^= 1;
    return ret;
}

static void BattleTriggerSoundCommand(u16 command) {
    g_AkaoCmd.opcode = command;
    g_AkaoCmd.params[0] = command;
    g_AkaoCmd.params[1] = command;
    AkaoExec();
}

// The battle goes on if the player has paused it: g_SavemapBusy is the pause flag of the battle.
void BattleEndPause(void) {
    if (g_SavemapBusy) {
        BattleTriggerSoundCommand(AKAO_RESUME_ALL);
    }
    g_SavemapBusy = 0;
}

#define FINISHED_DB (g_DbIndex == 0 ? &g_Db[1] : &g_Db[0])

// Joins the ordering tables of the finished frame into one list, back to front.
static void BattleLinkFrameOts(void) {
    setaddr(&g_Db[g_DbIndex == 0].otBackground[0], &FINISHED_DB->otStage[0]);
    setaddr(&g_Db[g_DbIndex == 0].otStage[1], &FINISHED_DB->otShadow[0]);
    setaddr(&g_Db[g_DbIndex == 0].otShadow[1], &FINISHED_DB->ot[LEN(g_Db[0].ot) - 1]);
    setaddr(&g_Db[g_DbIndex == 0].ot[0], &FINISHED_DB->otFront[LEN(g_Db[0].otFront) - 1]);
    setaddr(&g_Db[g_DbIndex == 0].otFront[0], &FINISHED_DB->otBanner[0]);
    setaddr(&g_Db[g_DbIndex == 0].otBanner[1], &FINISHED_DB->otScreen[0]);
}

// Called on every VSync. When the battle has finished a frame, starts drawing it and shows the one before. The
// menu is redrawn every time: BreakDraw stops the GPU so the menu can go ahead of the scene.
s32 BattleMenuVsyncUpdate(void) {
    OT_TYPE* brk;

    g_BattleMenuBufferFlipped = 0;
    HostSetSummonActive(!g_BattleActorsReady && g_BattleActingSlot < LEN(g_BattleModels) &&
                        g_BattleModels[g_BattleActingSlot].currentActionId == CMD_SUMMON);
    if (g_BattleMenuLastDbIndex != g_DbIndex) {
        g_BattleMenuBufferFlipped = 1;
        PutDispEnv(&g_CurrentDb->disp);
        PutDrawEnv(&g_CurrentDb->draw);
        if (!g_BattleSkipScreenClear) {
            ClearImage(&g_CurrentDb->draw.clip, g_CurrentDb->draw.r0, g_CurrentDb->draw.g0, g_CurrentDb->draw.b0);
        }
        BattleLinkFrameOts();
        DrawOTag(&FINISHED_DB->otBackground[LEN(g_Db[0].otBackground) - 1]);
        g_BattleMenuLimitReadyMask = g_BattleData.limitReadyMask;
        BattleTargetCursorReset();
        g_BattleEventLogCount = 0;
    }
    g_BattleMenuDbIndex ^= 1;
    BattleMenuResetPrimBuffer();
    ClearOTag(g_TargetCursorOt[g_BattleMenuDbIndex], 2);
    ClearOTag(g_BattleWidgetOt[g_BattleMenuDbIndex], LEN(g_BattleWidgetOt[0]));
    brk = BreakDraw();
    if (brk != BREAK_DRAW_BUSY) {
        BattleTargetCursorUpdate(g_TargetCursorOt[g_BattleMenuDbIndex]);
        while (IsIdleGPU(1)) {
        }
        ContinueDraw((OT_TYPE*)g_TargetCursorOt[g_BattleMenuDbIndex], brk);
    }
    setTile(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex]);
    if (HostWidescreen()) {
        setXY0(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex], -160, 0);
        setWH(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex], BATTLE_SCREEN_WIDTH + 320, BATTLE_MENU_HEIGHT);
    } else {
        setXY0(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex], 0, 0);
        setWH(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex], BATTLE_SCREEN_WIDTH, BATTLE_MENU_HEIGHT);
    }
    setRGB0(&g_BattleWidgetClearTiles[g_BattleMenuDbIndex], 0, 0, 0);
    AddPrim(g_BattleWidgetOt[g_BattleMenuDbIndex], &g_BattleWidgetClearTiles[g_BattleMenuDbIndex]);
    SetDefDrawEnv(&g_BattleWidgetDrawEnv, 0, BATTLE_MENU_Y(g_DbIndex), BATTLE_SCREEN_WIDTH, BATTLE_MENU_HEIGHT);
    g_BattleWidgetDrawEnv.isbg = 0;
    g_BattleWidgetDrawEnv.dfe = 1;
    SetDrawEnv(&g_BattleWidgetDrEnv, &g_BattleWidgetDrawEnv);
    AddPrim(g_BattleWidgetOt[g_BattleMenuDbIndex], &g_BattleWidgetDrEnv);
    BattleMenuDrawActiveWidgets(&g_BattleWidgetOt[g_BattleMenuDbIndex][1]);
    brk = BreakDraw();
    if (brk != BREAK_DRAW_BUSY) {
        while (IsIdleGPU(1)) {
        }
        ContinueDraw((OT_TYPE*)g_BattleWidgetOt[g_BattleMenuDbIndex], brk);
    }
    InputUpdateKeyStates();
    if (g_BattleMenuLastDbIndex != g_DbIndex) {
        g_BattleMenuLastDbIndex = g_DbIndex;
        InputUpdateBattleKeyStates();
        g_BattlePaused = g_SavemapBusy;
    }
    if (!g_SavemapBusy) {
        BattleMenuUpdate();
    }
    // Start pauses the fight, once it is running
    if ((g_Pad0KeysPressed & PAD_START) && g_BattlePhase == BATTLE_PHASE_RUNNING) {
        g_SavemapBusy ^= 1;
        BattleTriggerSoundCommand(g_SavemapBusy ? AKAO_PAUSE_ALL : AKAO_RESUME_ALL);
    }
    if (!g_SavemapBusy) {
        BattleVSyncUpdate();
    }
    g_BattleMenuFrameCount += 1;
    return g_BattleMenuFrameCount;
}

// The scene gets the picture above the menu strip, less 8 lines at the top.
void BattleInitDisplay(s32 w, s32 h, s32 screenZ, u8 r, u8 g, u8 b) {
    InputUpdateKeyStates();
    InputUpdateBattleKeyStates();
    InitGeom();
    SetGeomOffset(w / 2, h / 2);
    SetGeomScreen(screenZ);
    SetDefDrawEnv(&g_Db[0].draw, 0, 0, BATTLE_SCREEN_WIDTH, 472);
    g_Db[0].draw.isbg = 1;
    g_Db[0].draw.dfe = 1;
    PutDrawEnv(&g_Db[0].draw);
    VSync(0);
    SetDefDrawEnv(&g_Db[0].draw, 0, 0, w, h - BATTLE_MENU_HEIGHT);
    SetDefDrawEnv(&g_Db[1].draw, 0, 240, w, h - BATTLE_MENU_HEIGHT);
    SetDefDispEnv(&g_Db[0].disp, 0, 240, w, h);
    SetDefDispEnv(&g_Db[1].disp, 0, 0, w, h);
#if defined(RETAIL_PAL) || defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) ||               \
    defined(RETAIL_PAL_ES_REV1)
    // the picture has 240 of the 288 lines of a PAL screen
    g_Db[0].disp.screen.y = g_Db[1].disp.screen.y = 24;
#endif
    g_Db[0].draw.clip.y += 8;
    g_Db[0].draw.clip.h -= 8;
    g_Db[1].draw.clip.y += 8;
    g_Db[1].draw.clip.h -= 8;
    g_Db[0].draw.isbg = g_Db[1].draw.isbg = 0;
    g_Db[0].draw.dfe = g_Db[1].draw.dfe = 0;
    g_Db[0].draw.dtd = g_Db[1].draw.dtd = 1;
    g_Db[0].draw.r0 = r;
    g_Db[1].draw.r0 = r;
    g_Db[0].draw.g0 = g;
    g_Db[0].draw.b0 = b;
    g_Db[1].draw.g0 = g;
    g_Db[1].draw.b0 = b;
}

void BattleInitDisplayNoop(void) {}

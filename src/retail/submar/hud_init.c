//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"

#define SUB_TPAGE(info, abr) getTPage((info).mode, abr, (info).pixelRect.x, (info).pixelRect.y)

// Gives the palette to all sprites of a text and joins them to one list.
#define SUB_INIT_TEXT(text, last, palette)                                                         \
    for (i = 0; i < (last); i++) {                                                                 \
        (text)[i].clut = clut + (palette);                                                         \
        catPrim(&(text)[i], &(text)[i + 1]);                                                       \
    }                                                                                              \
    (text)[last].clut = clut + (palette);                                                          \
    termPrim(&(text)[last])

// Gives the display its texture pages and palettes, and joins the primitives of every part to a list.
void SubInitHud(void) {
    s32 i;
    u16 clut;
    s32 digit;
#ifdef RETAIL_JP
    s32 u;
    s32 v;
#endif

    clut = g_SubGaugeTimInfo.clut;
    ClearOTag(g_SubHudOt, SUB_LAYERS);
    ClearOTag(g_SubAlertOt, SUB_ALERT_LAYERS);

    for (i = 0; i < 4; i++) {
        SetDrawMode(&g_SubAlertSprites[i].mode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 1), 0);
        g_SubAlertSprites[i].sprite.clut = clut + SUB_CLUT_LAMP;
        MargePrim(&g_SubAlertSprites[i].mode, &g_SubAlertSprites[i].sprite);
    }
    g_SubAlertSprites[0].sprite.clut = clut + SUB_CLUT_ALARM;
    g_SubAlertSprites[1].sprite.clut = clut + SUB_CLUT_ALARM;

    SetDrawMode(&g_SubDepthGauge.titleMode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 1), 0);
    g_SubDepthGauge.title.clut = clut;
    MargePrim(&g_SubDepthGauge.titleMode, &g_SubDepthGauge.title);
    SetDrawMode(&g_SubDepthGauge.mode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 0), 0);
    catPrim(&g_SubDepthGauge.mode, &g_SubDepthGauge.parts[0]);
    for (i = 0; i < 6; i++) {
        g_SubDepthGauge.parts[i].clut = clut;
        g_SubDepthGauge.parts[i + 1].clut = clut;
        catPrim(&g_SubDepthGauge.parts[i], &g_SubDepthGauge.parts[i + 1]);
    }
    catPrim(&g_SubDepthGauge.titleMode, &g_SubDepthGauge.mode);

    SetDrawMode(&g_SubSpeedGauge.titleMode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 1), 0);
    g_SubSpeedGauge.title.clut = clut;
    MargePrim(&g_SubSpeedGauge.titleMode, &g_SubSpeedGauge.title);
    SetDrawMode(&g_SubSpeedGauge.mode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 0), 0);
    catPrim(&g_SubSpeedGauge.mode, &g_SubSpeedGauge.parts[0]);
    for (i = 0; i < 6; i++) {
        g_SubSpeedGauge.parts[i].clut = clut;
        g_SubSpeedGauge.parts[i + 1].clut = clut;
        catPrim(&g_SubSpeedGauge.parts[i], &g_SubSpeedGauge.parts[i + 1]);
    }
    catPrim(&g_SubSpeedGauge.titleMode, &g_SubSpeedGauge.mode);

    g_SubPitchGauge[0].clut = clut;
    g_SubPitchGauge[1].clut = clut;
    g_SubPitchGauge[2].clut = clut;
    g_SubPitchGauge[3].clut = clut;
    catPrim(&g_SubPitchGauge[0], &g_SubPitchGauge[1]);
    catPrim(&g_SubPitchGauge[1], &g_SubPitchGauge[2]);
    catPrim(&g_SubPitchGauge[2], &g_SubPitchGauge[3]);
    termPrim(&g_SubPitchGauge[3]);

    g_SubDepthReadout.pointer.clut = clut;
    catPrim(&g_SubDepthReadout.pointer, &g_SubDepthReadout.digits[0]);
    for (i = 0; i < 3; i++) {
        g_SubDepthReadout.digits[i].clut = clut;
        catPrim(&g_SubDepthReadout.digits[i], &g_SubDepthReadout.digits[i + 1]);
    }
    g_SubDepthReadout.digits[3].clut = clut;
    termPrim(&g_SubDepthReadout.digits[3]);

    g_SubSpeedReadout.pointer.clut = clut;
    catPrim(&g_SubSpeedReadout.pointer, &g_SubSpeedReadout.digits[0]);
    for (i = 0; i < 3; i++) {
        g_SubSpeedReadout.digits[i].clut = clut;
        catPrim(&g_SubSpeedReadout.digits[i], &g_SubSpeedReadout.digits[i + 1]);
    }
    g_SubSpeedReadout.digits[3].clut = clut;
    termPrim(&g_SubSpeedReadout.digits[3]);

    g_SubCompass[0].clut = clut;
    g_SubCompass[1].clut = clut;
    g_SubCompass[2].clut = clut;
    catPrim(&g_SubCompass[0], &g_SubCompass[2]);
    catPrim(&g_SubCompass[1], &g_SubCompass[2]);
    termPrim(&g_SubCompass[2]);

    SetDrawMode(&g_SubHullBar.barMode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 1), 0);
    SetDrawMode(&g_SubHullBar.mode, 0, 0, SUB_TPAGE(g_SubGaugeTimInfo, 0), 0);
    g_SubHullBar.frame.clut = clut;
    MargePrim(&g_SubHullBar.barMode, &g_SubHullBar.bar);
    MargePrim(&g_SubHullBar.mode, &g_SubHullBar.frame);
    catPrim(&g_SubHullBar.barMode, &g_SubHullBar.mode);
    termPrim(&g_SubHullBar.mode);

    g_SubRightDial.beam.tpage = SUB_TPAGE(g_SubGaugeTimInfo, 0);
    g_SubRightDial.parts[0].clut = clut + SUB_CLUT_DIAL;
    g_SubRightDial.parts[1].clut = clut;
    g_SubRightDial.beam.clut = clut + SUB_CLUT_ALARM;
    MargePrim(&g_SubRightDial.parts[0], &g_SubRightDial.parts[1]);
    catPrim(&g_SubRightDial.parts[0], &g_SubRightDial.beam);
    termPrim(&g_SubRightDial.beam);

    g_SubLeftDial.beam.tpage = SUB_TPAGE(g_SubGaugeTimInfo, 0);
    g_SubLeftDial.parts[0].clut = clut + SUB_CLUT_DIAL;
    g_SubLeftDial.parts[1].clut = clut;
    g_SubLeftDial.beam.clut = clut + SUB_CLUT_ALARM;
    g_SubLeftDial.label.clut = clut;
    MargePrim(&g_SubLeftDial.parts[0], &g_SubLeftDial.parts[1]);
    catPrim(&g_SubLeftDial.parts[0], &g_SubLeftDial.beam);
    catPrim(&g_SubLeftDial.beam, &g_SubLeftDial.label);
    termPrim(&g_SubLeftDial.label);

    g_SubLeftLamp[0].clut = clut;
    g_SubLeftLamp[1].clut = clut;
    MargePrim(&g_SubLeftLamp[0], &g_SubLeftLamp[1]);
    termPrim(&g_SubLeftLamp[0]);
    g_SubRightSignal[0].clut = clut;
    g_SubRightSignal[1].clut = clut;
    MargePrim(&g_SubRightSignal[0], &g_SubRightSignal[1]);
    termPrim(&g_SubRightSignal[0]);
    g_SubLeftSignal[0].clut = clut;
    g_SubLeftSignal[1].clut = clut;
    MargePrim(&g_SubLeftSignal[0], &g_SubLeftSignal[1]);
    termPrim(&g_SubLeftSignal[0]);

    for (i = 0; i < SUB_TUBES; i++) {
        g_SubTubeLamps[i].clut = clut;
    }
    for (i = SUB_TUBES; i < SUB_TUBES * 2; i++) {
        g_SubTubeLamps[i].clut = clut + SUB_CLUT_LAMP;
    }
    for (i = 0; i < SUB_TUBES * 2 - 1; i++) {
        catPrim(&g_SubTubeLamps[i], &g_SubTubeLamps[i + 1]);
    }
    termPrim(&g_SubTubeLamps[SUB_TUBES * 2 - 1]);

    g_SubHelp.clut = clut + SUB_CLUT_HELP;
#ifdef RETAIL_JP
    // The story has no line about giving up.
    if (g_SubMission == 0) {
        u = 0;
        v = 96;
    } else {
        u = 128;
        v = 96;
    }
    g_SubHelp.u0 = u;
    g_SubHelp.v0 = v;
#else
    g_SubHelp.u0 = 0;
    g_SubHelp.v0 = 96;
#endif
    termPrim(&g_SubHelp);

    SUB_INIT_TEXT(g_SubClock, 5, SUB_CLUT_CLOCK);

    SetDrawMode(&g_SubTextMode, 0, 0, SUB_TPAGE(g_SubTextTimInfo, 1), 0);
    addPrim(&g_SubHudOt[SUB_LAYER_TEXT_MODE], &g_SubTextMode);
    SetDrawMode(&g_SubRedTint.mode, 0, 0, SUB_TPAGE(g_SubTextTimInfo, 1), 0);
    MargePrim(&g_SubRedTint.mode, &g_SubRedTint.tile);
    termPrim(&g_SubRedTint.mode);

    SUB_INIT_TEXT(g_SubTextComplete, SUB_COMPLETE_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextIncomplete, SUB_INCOMPLETE_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextTimeLimit, SUB_TIME_LIMIT_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextPause, SUB_PAUSE_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextQuit, SUB_QUIT_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextScore, SUB_SCORE_LAST, SUB_CLUT_TEXT);
    SUB_INIT_TEXT(g_SubTextTarget, SUB_TARGET_LAST, SUB_CLUT_TEXT);
    digit = g_SubEnemyTotal / 10;
    g_SubTextTarget[SUB_TARGET_LAST - 1].u0 = digit * 16;
    digit = g_SubEnemyTotal % 10;
    g_SubTextTarget[SUB_TARGET_LAST].u0 = digit * 16;
}

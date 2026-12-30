//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// The first and the last primitive of every layer of the display, by the number of SubSetHudLayer.
SubPrimSpan g_SubHudPrims[SUB_LAYERS] = {
    {&g_SubDepthGauge.titleMode, &g_SubDepthGauge.parts[6]},
    {&g_SubSpeedGauge.titleMode, &g_SubSpeedGauge.parts[6]},
    {&g_SubPitchGauge[0], &g_SubPitchGauge[3]},
    {&g_SubDepthReadout.pointer, &g_SubDepthReadout.digits[3]},
    {&g_SubSpeedReadout.pointer, &g_SubSpeedReadout.digits[3]},
    {&g_SubCompass[0], &g_SubCompass[2]},
    {&g_SubHullBar.barMode, &g_SubHullBar.mode},
    {&g_SubRightDial.parts[0], &g_SubRightDial.beam},
    {&g_SubLeftDial.parts[0], &g_SubLeftDial.label},
    {&g_SubLeftLamp[0], &g_SubLeftLamp[0]},
    {&g_SubRightSignal[0], &g_SubRightSignal[0]},
    {&g_SubLeftSignal[0], &g_SubLeftSignal[0]},
    {&g_SubTubeLamps[0], &g_SubTubeLamps[SUB_TUBES * 2 - 1]},
    {&g_SubClock[0], &g_SubClock[5]},
    {NULL, NULL},
    {&g_SubHelp, &g_SubHelp},
    {NULL, NULL}, // SubShowMessage
    {NULL, NULL}, // SubShowSecondMessage
    {NULL, NULL},
    {&g_SubRedTint.mode, &g_SubRedTint.mode},
};

// The messages, by the number of SubShowMessage: first those of the ways to end, see SUB_END_WON.
SubPrimSpan g_SubMessagePrims[SUB_MESSAGES] = {
    {NULL, NULL},
    {&g_SubTextComplete[0], &g_SubTextComplete[SUB_COMPLETE_LAST]},
    {&g_SubTextIncomplete[0], &g_SubTextIncomplete[SUB_INCOMPLETE_LAST]},
    {&g_SubTextTimeLimit[0], &g_SubTextTimeLimit[SUB_TIME_LIMIT_LAST]},
    {&g_SubTextPause[0], &g_SubTextPause[SUB_PAUSE_LAST]},
    {&g_SubTextQuit[0], &g_SubTextQuit[SUB_QUIT_LAST]},
    {&g_SubTextScore[0], &g_SubTextScore[SUB_SCORE_LAST]},
    {&g_SubTextTarget[0], &g_SubTextTarget[SUB_TARGET_LAST]},
};

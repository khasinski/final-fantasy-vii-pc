//! PSYQ=4.0 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP_INT,PAL_FR,PAL_DE,PAL_ES: PSYQ=4.0 CC1=2.7.2 O=0

#include <libetc.h>
#include "chocobo_retail.h"

// Called twice: only the second call finds the course in memory and the class for the animation divisor.
void ChocoboRaceInit(void) {
    u32 pad;

    g_ChocoboTrack = (ChocoboTrack*)CHOCOBO_TRACK_ADDRESS;
    g_ChocoboSegCount = g_ChocoboTrack->count;
    g_ChocoboSegments = TRACK_PART(ChocoboTrackSegment, segments);
    g_ChocoboCanSkip = 0;
    g_ChocoboFadeAlpha = CHOCOBO_FADE_BLACK - 1;
    g_ChocoboFadeSpeed = -CHOCOBO_FADE_STEP;
    // The progress of the story, which opens the better prizes.
    g_ChocoboBonusFlag = ((Savemap.memory_bank_1[0] + (Savemap.memory_bank_1[1] * 256)) >= 1000) ? -1 : 0;
#ifndef RETAIL_JP
    g_ChocoboSnapCamera = -1;
#endif
    // Debug keys: the second pad with all four symbol buttons chooses Cid or Tifa as the rider.
    pad = InputReadPadsRaw() >> 16;
    if ((pad & (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE | PAD_CIRCLE)) ==
        (PAD_TRIANGLE | PAD_CROSS | PAD_SQUARE | PAD_CIRCLE)) {
        if (pad & PAD_R1) {
            Savemap.memory_bank_3[CHOCOBO_VAR_RIDER] = 1;
        }
        if (pad & PAD_R2) {
            Savemap.memory_bank_3[CHOCOBO_VAR_RIDER] = 2;
        }
    }
    if (Savemap.memory_bank_3[CHOCOBO_VAR_NO_BETTING]) {
        Savemap.memory_bank_3[CHOCOBO_VAR_PLAYER_RACING] = 0xFF;
    }
    g_ChocoboAnimationDivisor = (g_ChocoboRaceClass + 3) * 2;
    g_ChocoboRaceClass = Savemap.memory_bank_3[CHOCOBO_VAR_CLASS];
    g_ChocoboFrame = 0;
    g_ChocoboBetState = 0;
    g_ChocoboFocusRacer = 0;
    g_ChocoboEventIndex = -1;
    g_ChocoboEventRacer = -1;
    if (Savemap.memory_bank_3[CHOCOBO_VAR_PLAYER_RACING]) {
        g_ChocoboPlayerRacing = -1;
    } else {
        g_ChocoboPlayerRacing = 0;
    }
    g_ChocoboRaceTime = 0;
    g_ChocoboFinishTime = 0;
    g_ChocoboRaceStarted = 0;
    g_ChocoboChaseCamera = 1;
    g_ChocoboAnchorRacer = -1;
    g_ChocoboFinalSpurt = 0;
    g_ChocoboFinishCameraRacer = -1;
    g_ChocoboRacers[0].cryDelay = 30;
    g_ChocoboFocusRacer = 0;
}

void ChocoboInitSound(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_FOUR_SOUNDS;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[4] = 0;
    g_AkaoCmd.params[3] = 0;
    g_AkaoCmd.params[2] = 0;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT1;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT0;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT3;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
}

void ChocoboInit(void) {
    s32 i;
    RECT rect = {0, 0, 320, 480};

    SetGeomOffset(160, 120);
    SetGeomScreen(CHOCOBO_SCREEN_DISTANCE);
    SetDispMask(1);
    SetDefDrawEnv(&g_ChocoboBuffers[0].draw, 0, 0, 320, 232);
    SetDefDrawEnv(&g_ChocoboBuffers[1].draw, 0, 240, 320, 232);
    g_ChocoboBuffers[1].draw.tpage = g_ChocoboBuffers[0].draw.tpage = GetTPage(0, 1, 0, 0);
    g_ChocoboBuffers[1].draw.isbg = g_ChocoboBuffers[0].draw.isbg = 0;
    SetDefDispEnv(&g_ChocoboBuffers[0].disp, 0, 240, 320, 232);
#if defined(RETAIL_PAL) || defined(CHOCOBO_TRANSLATED)
    g_ChocoboBuffers[0].disp.screen.y = 24;
#endif
    SetDefDispEnv(&g_ChocoboBuffers[1].disp, 0, 0, 320, 232);
#if defined(RETAIL_PAL) || defined(CHOCOBO_TRANSLATED)
    g_ChocoboBuffers[1].disp.screen.y = 24;
#endif
    g_ChocoboBuffers[0].draw.dfe = g_ChocoboBuffers[1].draw.dfe = 1;
    ClearOTagR(g_ChocoboBuffers[0].ot, LEN(g_ChocoboBuffers[0].ot));
    ClearOTagR(g_ChocoboBuffers[1].ot, LEN(g_ChocoboBuffers[1].ot));
    ClearOTag(g_ChocoboBuffers[0].backdropOt, LEN(g_ChocoboBuffers[0].backdropOt));
    ClearOTag(g_ChocoboBuffers[1].backdropOt, LEN(g_ChocoboBuffers[1].backdropOt));
    ClearImage(&rect, 0, 0, 0);
    SetBackColor(64, 64, 64);
    SetDispMask(1);
    PutDispEnv(&g_ChocoboBuffers[0].disp);
    PutDrawEnv(&g_ChocoboBuffers[1].draw);
    srand(VSync(-1));
    ChocoboRaceInit();
    g_ChocoboState0 = 0;
    g_ChocoboState1 = 0;
    g_ChocoboState2 = 0;
    ChocoboLoadMusic();
    ChocoboLoadTrackData(Savemap.memory_bank_3[CHOCOBO_VAR_COURSE], Savemap.memory_bank_3[CHOCOBO_VAR_CLASS]);
    g_ChocoboEvent = *TRACK_PART(ChocoboTrackEvent, events);
    if (g_ChocoboPlayerRacing) {
        g_ChocoboEvent.type = CAMERA_CHASE;
    }
    g_ChocoboEvent.type = CAMERA_CHASE;
    for (i = 0; i < NUM_CHOCOBO; i++) {
        SetPolyF4(&g_ChocoboBuffers[0].racerMarkers[i]);
        SetPolyF4(&g_ChocoboBuffers[1].racerMarkers[i]);
        setRGB0(g_ChocoboBuffers[0].racerMarkers + i, (i & 2) ? 255 : 0, (i & 4) ? 255 : 0, (i & 1) ? 255 : 0);
        setRGB0(g_ChocoboBuffers[1].racerMarkers + i, (i & 2) ? 255 : 0, (i & 4) ? 255 : 0, (i & 1) ? 255 : 0);
    }
    g_ChocoboBuffers[0].tint.x0 = g_ChocoboBuffers[0].tint.x2 = g_ChocoboBuffers[0].tint.y0 =
        g_ChocoboBuffers[0].tint.y1 = 0;
    g_ChocoboBuffers[0].tint.x1 = g_ChocoboBuffers[0].tint.x3 = 320;
    g_ChocoboBuffers[0].tint.y2 = g_ChocoboBuffers[0].tint.y3 = 232;
    SetPolyF4(&g_ChocoboBuffers[0].tint);
    SetSemiTrans(&g_ChocoboBuffers[0].tint, 1);
    g_ChocoboBuffers[1].tint = g_ChocoboBuffers[0].tint;

    g_ChocoboBuffers[0].courseMap = g_ChocoboCourseMapTemplate;
    SetPolyFT4(&g_ChocoboBuffers[0].courseMap);
    SetSemiTrans(&g_ChocoboBuffers[0].courseMap, 1);
    g_ChocoboBuffers[0].courseMap.clut = GetClut(576, 128);
    g_ChocoboBuffers[0].courseMap.tpage = GetTPage(0, 0, 384, 0);
    g_ChocoboBuffers[1].courseMap = g_ChocoboBuffers[0].courseMap;

    g_ChocoboBuffers[0].gaugeFrame = g_ChocoboGaugeFrameTemplate;
    SetPolyFT4(&g_ChocoboBuffers[0].gaugeFrame);
    SetSemiTrans(&g_ChocoboBuffers[0].gaugeFrame, 1);
    g_ChocoboBuffers[0].gaugeFrame.clut = GetClut(576, 129);
    g_ChocoboBuffers[0].gaugeFrame.tpage = GetTPage(0, 0, 384, 0);
    g_ChocoboBuffers[1].gaugeFrame = g_ChocoboBuffers[0].gaugeFrame;

    SetPolyF4(&g_ChocoboBuffers[0].gaugeFill);
    g_ChocoboBuffers[0].gaugeFill.x0 = g_ChocoboBuffers[0].gaugeFill.x2 = 25;
    g_ChocoboBuffers[0].gaugeFill.x1 = g_ChocoboBuffers[0].gaugeFill.x3 = 30;
    g_ChocoboBuffers[0].gaugeFill.y2 = g_ChocoboBuffers[0].gaugeFill.y3 = 209;
    g_ChocoboBuffers[1].gaugeFill = g_ChocoboBuffers[0].gaugeFill;
#ifdef RETAIL_JP
    // The data of g_ChocoboDrawState already has these values.
    g_ChocoboDrawState.disp[0].isinter = g_ChocoboDrawState.disp[1].isinter = 0;
    g_ChocoboDrawState.draw[0].dfe = g_ChocoboDrawState.draw[1].dfe = 0;
    g_ChocoboDrawState.draw[0].isbg = g_ChocoboDrawState.draw[1].isbg = 1;
    g_ChocoboDrawState.otBits = 12;
    g_ChocoboDrawState.draw[0].r0 = g_ChocoboDrawState.draw[1].r0 = 0;
    g_ChocoboDrawState.draw[0].g0 = g_ChocoboDrawState.draw[1].g0 = 0;
    g_ChocoboDrawState.draw[0].b0 = g_ChocoboDrawState.draw[1].b0 = 0;
    g_ChocoboDrawState.draw[0].dtd = g_ChocoboDrawState.draw[1].dtd = 1;
#endif
    ChocoboInitModels(g_ChocoboModelData, Savemap.memory_bank_3[CHOCOBO_VAR_COURSE]);
    ChocoboLoadRacerPalettes();
}

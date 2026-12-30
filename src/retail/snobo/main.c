//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include <game.h>
#include <akao.h>
#include "run.h"
#include "tmd.h"
#include <libgpu.h>

// Entry of the module: the ride down the mountain in the story.
void MINI_Snobo(void) {
    g_AkaoCmd.opcode = AKAO_SET_ALL_PAN;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    SnowLoadSounds();
    SnowLoadTextures();
    SnowLoadModels();
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    SnowStartRun(0, 0, SNOW_STATE_READY);
    SnowResetScript();
    SnowInitHud();
    g_SnowFrameIdx = 0;
    g_SnowRunning = 1;
    ClearImage(&g_SnowScreens, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    g_SnowTrackYaw = 0;
    g_SnowSegYaw = 0;
    g_SnowFade.timer = 0;
    g_SnowMainState = SnowMainFadeIn;
    while (g_SnowRunning) {
        SnowReadPad();
        SnowSwapDrawBuffers();
        g_SnowMainState();
        g_SnowSavedSp = SetSp(SNOW_SCRATCH_STACK);
        g_SnowPrim = SnowDrawTmdQueue((SnowTmdHeader*)SNOW_MODEL_BUFFER, g_SnowOt, g_SnowPrim);
        SetSp(g_SnowSavedSp);
        SnowSwapBuffers();
        SystemCdromReadChain();
        g_SnowFrameCounter++;
    }
    SetDispMask(1);
    SnowInitSound();
    SnowSaveCourseLocation();
}

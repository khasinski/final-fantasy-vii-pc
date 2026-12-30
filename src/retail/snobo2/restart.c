//! PSYQ=3.6 CC1=2.6.3 COMM=true
#define SNOW_SECOND_COURSE
#include "../snobo/run.h"
#include "finish.h"

void SnowMainRestart(void) {
    SnowInitSound();
    SnowStartAmbience();
    SnowStartRun(0, 0, SNOW_STATE_READY);
    SnowFillScreen(0xFFFFFF, g_SnowOt);
    g_SnowMainState = SnowMainTitle;
}

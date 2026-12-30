//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "music.h"

void SnowPlaySfx(s32 channel, s32 sound, s32 volume) {
    if (volume) {
        g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT2 - 1 + channel;
        g_AkaoCmd.params[0] = volume;
        AkaoExec();
    }
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT2 - 1 + channel;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = sound;
    AkaoExec();
}

void SnowInitSound(void) { SnowPlayMusic(); }

#ifdef SNOW_SECOND_COURSE
void SnowStartFadeOut(void) {
    g_AkaoCmd.opcode = AKAO_SLIDE_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = 30;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 30;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
}

void SnowStartAmbience(void) { SnowPlayAmbience(); }
#endif

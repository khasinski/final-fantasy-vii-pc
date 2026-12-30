#ifndef RETAIL_SNOW_MUSIC_H
#define RETAIL_SNOW_MUSIC_H

#include <game.h>
#include <akao.h>
#include "snow.h"

// Starts the music and puts everything that changes the sound back to normal.
static inline void SnowPlayMusic(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (uintptr_t)(g_SnowBgmOffset + SNOW_SOUND_BUFFER);
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_TEMPO_AND_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_PLAY_FOUR_SOUNDS;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = 0;
    g_AkaoCmd.params[2] = 0;
    g_AkaoCmd.params[3] = 0;
    g_AkaoCmd.params[4] = 0;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
}

// Lets the sound of the wind come up slowly.
static inline void SnowPlayAmbience(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (uintptr_t)(g_SnowAmbienceOffset + SNOW_SOUND_BUFFER);
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_BETWEEN_TARGETS;
    g_AkaoCmd.params[0] = 300;
    g_AkaoCmd.params[1] = 0;
    g_AkaoCmd.params[2] = AKAO_VOL_MAX;
    AkaoExec();
}

#endif

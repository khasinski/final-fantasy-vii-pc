//! PSYQ=3.3 CC1=2.6.3
// The music and the sounds of the world map.
#include "world_sound.h"
#include <akao.h>

void WorldInitMusicData(WorldDataHeader* file) {
    u32* music;
    s32 i;

    music = SECTION(file, file->music[0]);
    for (i = 0; i < MUSIC_WORDS; i++) {
        g_WorldMusic[i] = music[i];
    }
    for (i = 0; i < NUM_WORLD_TRACKS; i++) {
        g_WorldMusicTracks[i] = (uintptr_t)&g_WorldMusic[(file->music[i] - file->music[0]) >> 2];
    }
    g_WorldMusicForced = 0;
    g_WorldMusicTrack = 0;
}

void WorldSetMusicForced(s32 on) { g_WorldMusicForced = on; }

void PlayMusicTrack(s32 track) {
    s32 previous;

    if (g_WorldMusicForced) {
        g_AkaoCmd.opcode = track != MUSIC_OVERWORLD
                               ? g_WorldMusicTrack == MUSIC_OVERWORLD ? AKAO_PLAY_MUSIC_SAVE_CURR : AKAO_PLAY_MUSIC
                               : AKAO_FADE_PLAY_MUSIC;
        g_AkaoCmd.params[0] = g_WorldMusicTracks[track - 1];
        g_AkaoCmd.params[1] = 4; // steps of the fade for each voice
        AkaoExec();
    }
    previous = g_WorldMusicTrack;
    g_WorldMusicTrack = track;
    g_WorldPreviousMusic = previous;
}

void WorldPlayCurrentMusicTrack(void) { PlayMusicTrack(g_WorldMusicTrack); }

s32 WorldGetCurrentMusicTrack(void) { return g_WorldMusicTrack; }

void WorldPlaySound(u32 sound) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = sound;
    AkaoExec();
}

void WorldStopSounds(void) {
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_REVERB_MUL;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();

    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
}

void WorldSetMusicVolume(u32 volume) {
    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = volume;
    AkaoExec();
}

void WorldSlideSoundPitch(u32 time, s32 pitch) {
    g_AkaoCmd.opcode = AKAO_SLIDE_ALL_PITCH;
    g_AkaoCmd.params[0] = time;
    g_AkaoCmd.params[1] = pitch;
    AkaoExec();
}

// Starts a sound unless one with the same or a higher number plays. The negative number stops it
void ToggleAmbientSound(s32 sound) {
    if (g_WorldAmbientSound < sound) {
        g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
        g_WorldAmbientSound = sound;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = sound;
        AkaoExec();
    } else if (sound == -g_WorldAmbientSound) {
        g_WorldAmbientSound = 0;
        g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
    }
}

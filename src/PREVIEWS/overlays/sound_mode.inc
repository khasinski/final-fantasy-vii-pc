// Tells the sound driver the mode chosen in the config menu.
static void SetSoundMode(s32 mode) {
    switch (mode) {
    case SOUND_MONO:
        g_AkaoCmd.opcode = AKAO_SET_MONO_MODE;
        g_AkaoCmd.params[0] = AKAO_SET_MONO_MODE;
        g_AkaoCmd.params[1] = AKAO_SET_MONO_MODE;
        break;
    case SOUND_STEREO:
        g_AkaoCmd.opcode = AKAO_SET_STEREO_MODE;
        g_AkaoCmd.params[0] = AKAO_SET_STEREO_MODE;
        g_AkaoCmd.params[1] = AKAO_SET_STEREO_MODE;
        break;
    case SOUND_WIDE:
        g_AkaoCmd.opcode = AKAO_SET_STEREO_CHANNELS;
        g_AkaoCmd.params[0] = AKAO_SET_STEREO_CHANNELS;
        g_AkaoCmd.params[1] = AKAO_SET_STEREO_CHANNELS;
        break;
    }
    AkaoExec();
}

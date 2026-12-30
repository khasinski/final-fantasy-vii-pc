#ifndef AKAO_H
#define AKAO_H

#define AKAO_PAN_LEFT 0x00
#define AKAO_PAN_CENTER 0x40
#define AKAO_PAN_RIGHT 0x7F
#define AKAO_PAN_MAX 0x7F
#define AKAO_VOL_MAX 0x7F
#define AKAO_SUSTAIN_RATE_MAX 0x7F

// First of the two channels of each sound effect slot
#define AKAO_SFX_SLOT_0 0x30
#define AKAO_SFX_SLOT_1 0x32
#define AKAO_SFX_SLOT_2 0x34
#define AKAO_SFX_SLOT_3 0x36

#define AKAO_MUSIC 0x0
#define AKAO_SOUND 0x1
#define AKAO_MENU 0x2

#define AKAO_STEREO 0x1
#define AKAO_MONO 0x2
#define AKAO_STEREO_CHANNELS 0x4 // stereo with one side of every voice in opposite phase

// AkaoChannel.sfxMask, for the music as well
#define AKAO_SFX_LEGATO 0x1
#define AKAO_SFX_LEGATO_PREV 0x2
#define AKAO_SFX_FULL_LENGTH 0x4

#define AKAO_CONTROL_PAUSE_MUSIC_UPDATE 0x001
#define AKAO_CONTROL_PAUSE_SFX 0x002
#define AKAO_CONTROL_FAST_FORWARD 0x004  // twice the updates, each a tick whatever the tempo; nothing sets it
#define AKAO_CONTROL_REVERB_ENABLE 0x010 // on all voices, whatever the sequences say
#define AKAO_CONTROL_STATE_SAVED 0x100   // AKAO_SAVE_STATE has sounds in the second set of music channels

#define AKAO_UPDATE_SPU_VOICE (SPU_VOICE_VOLL | SPU_VOICE_VOLR)
#define AKAO_UPDATE_SPU_ADSR                                                                                           \
    (SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR |      \
     SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_RR | SPU_VOICE_ADSR_SL)
#define AKAO_UPDATE_SPU_BASE_WOR                                                                                       \
    (SPU_VOICE_WDSA | SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_AR | SPU_VOICE_ADSR_DR |            \
     SPU_VOICE_ADSR_SR | SPU_VOICE_ADSR_SL | SPU_VOICE_LSAX)
#define AKAO_UPDATE_SPU_BASE (AKAO_UPDATE_SPU_BASE_WOR | SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_RR)
#define AKAO_UPDATE_SPU_ALL (AKAO_UPDATE_SPU_BASE | AKAO_UPDATE_SPU_VOICE | SPU_VOICE_PITCH)

// AkaoChannel.updateFlags
#define AKAO_UPDATE_VIBRATO 0x1
#define AKAO_UPDATE_TREMOLO 0x2
#define AKAO_UPDATE_PAN_LFO 0x4
#define AKAO_UPDATE_DRUM_MODE 0x8
#define AKAO_UPDATE_SIDE_CHAIN_PITCH 0x10
#define AKAO_UPDATE_SIDE_CHAIN_VOL 0x20
#define AKAO_UPDATE_OVERLAY 0x100
#define AKAO_UPDATE_ALTERNATIVE 0x200
#define AKAO_UPDATE_ALT_KEYED 0x400 // the note sounds on the alternative voice
#define AKAO_UPDATE_LFO_MASK                                                                                           \
    (AKAO_UPDATE_VIBRATO | AKAO_UPDATE_TREMOLO | AKAO_UPDATE_PAN_LFO | AKAO_UPDATE_SIDE_CHAIN_PITCH |                  \
     AKAO_UPDATE_SIDE_CHAIN_VOL)

// AkaoChannelConfig.updateFlags
#define AKAO_UPDATE_NOISE_CLOCK 0x10
#define AKAO_UPDATE_REVERB 0x80

#define AKAO_OP_TIE 0x84
#define AKAO_OP_REST 0x8F
#define AKAO_OP_FIRST_UNUSED 0x9A

// Sequence opcodes (0xA0..0xFF)
#define AKAO_OP_FINISH_CHANNEL 0xA0
#define AKAO_OP_LOOP_RETURN_TIMES 0xC9
#define AKAO_OP_LOOP_RETURN 0xCA
#define AKAO_OP_SFX_RESET 0xCB
#define AKAO_OP_LEGATO_OFF 0xCD
#define AKAO_OP_FULL_LENGTH_OFF 0xD1
#define AKAO_OP_PORTAMENTO_OFF 0xDB
#define AKAO_OP_JUMP 0xEE
#define AKAO_OP_JUMP_CONDITIONAL 0xEF
#define AKAO_OP_LOOP_JUMP_TIMES 0xF0
#define AKAO_OP_LOOP_BREAK_TIMES 0xF1

typedef enum {
    AKAO_PLAY_MUSIC = 0x10,
    AKAO_PLAY_MUSIC_SAVE_CURR = 0x14,
    AKAO_PLAY_MUSIC_SWAP_SAVED = 0x15,
    AKAO_FADE_PLAY_MUSIC = 0x18,
    AKAO_FADE_PLAY_MUSIC_SAVE_CURR = 0x19,
    AKAO_PLAY_SOUND = 0x20,
    AKAO_PLAY_TWO_SOUNDS = 0x21,
    AKAO_PLAY_THREE_SOUNDS = 0x22,
    AKAO_PLAY_FOUR_SOUNDS = 0x23,
    AKAO_PLAY_ONE_CONSECUTIVE_SOUND = 0x24,
    AKAO_PLAY_TWO_CONSECUTIVE_SOUNDS = 0x25,
    AKAO_PLAY_THREE_CONSECUTIVE_SOUNDS = 0x26,
    AKAO_PLAY_FOUR_CONSECUTIVE_SOUNDS = 0x27,
    AKAO_PLAY_SLOT2 = 0x28, // Alias for AKAO_PLAY_SOUND
    AKAO_PLAY_SLOT1 = 0x29,
    AKAO_PLAY_SLOT0 = 0x2A,
    AKAO_PLAY_SLOT3 = 0x2B,
    AKAO_PLAY_MENU_SOUND = 0x30,
    AKAO_PLAY_DIRECT = 0x34,
    AKAO_SET_STEREO_MODE = 0x80,
    AKAO_SET_MONO_MODE = 0x81,
    AKAO_SET_STEREO_CHANNELS = 0x82,
    AKAO_SET_MUTE_MUSIC_MASK = 0x90,
    AKAO_SET_CONDITION = 0x92,
    AKAO_RESUME_ALL = 0x98,
    AKAO_PAUSE_ALL = 0x99,
    AKAO_RESUME_MUSIC = 0x9A,
    AKAO_PAUSE_MUSIC = 0x9B,
    AKAO_RESUME_SFX = 0x9C,
    AKAO_PAUSE_SFX = 0x9D,
    AKAO_SET_VOL_BALANCE_SLOT2 = 0xA0,
    AKAO_SET_VOL_BALANCE_SLOT1 = 0xA1,
    AKAO_SET_VOL_BALANCE_SLOT0 = 0xA2,
    AKAO_SET_VOL_BALANCE_SLOT3 = 0xA3,
    AKAO_SLIDE_VOL_BALANCE_SLOT2 = 0xA4,
    AKAO_SLIDE_VOL_BALANCE_SLOT1 = 0xA5,
    AKAO_SLIDE_VOL_BALANCE_SLOT0 = 0xA6,
    AKAO_SLIDE_VOL_BALANCE_SLOT3 = 0xA7,
    AKAO_SET_PAN_SLOT2 = 0xA8,
    AKAO_SET_PAN_SLOT1 = 0xA9,
    AKAO_SET_PAN_SLOT0 = 0xAA,
    AKAO_SET_PAN_SLOT3 = 0xAB,
    AKAO_SLIDE_PAN_SLOT2 = 0xAC,
    AKAO_SLIDE_PAN_SLOT1 = 0xAD,
    AKAO_SLIDE_PAN_SLOT0 = 0xAE,
    AKAO_SLIDE_PAN_SLOT3 = 0xAF,
    AKAO_SET_PITCH_SLOT2 = 0xB0,
    AKAO_SET_PITCH_SLOT1 = 0xB1,
    AKAO_SET_PITCH_SLOT0 = 0xB2,
    AKAO_SET_PITCH_SLOT3 = 0xB3,
    AKAO_SLIDE_PITCH_SLOT2 = 0xB4,
    AKAO_SLIDE_PITCH_SLOT1 = 0xB5,
    AKAO_SLIDE_PITCH_SLOT0 = 0xB6,
    AKAO_SLIDE_PITCH_SLOT3 = 0xB7,
    AKAO_SET_ALL_VOL_BALANCE = 0xB8,
    AKAO_SLIDE_ALL_VOL_BALANCE = 0xB9,
    AKAO_SET_ALL_PAN = 0xBA,
    AKAO_SLIDE_ALL_PAN = 0xBB,
    AKAO_SET_ALL_PITCH = 0xBC,
    AKAO_SLIDE_ALL_PITCH = 0xBD,
    AKAO_VOLUME_SET = 0xC0,
    AKAO_VOL_SLIDE_FROM_CURR = 0xC1,
    AKAO_VOL_SLIDE_BETWEEN_TARGETS = 0xC2,
    AKAO_SET_CD_VOL = 0xC8,
    AKAO_CD_VOL_SLIDE_FROM_CURR = 0xC9,
    AKAO_CD_VOL_SLIDE_BETWEEN_TARGETS = 0xCA,
    AKAO_SET_TEMPO = 0xD0,
    AKAO_TEMPO_SLIDE_FROM_CURR = 0xD1,
    AKAO_TEMPO_SLIDE_BETWEEN_TARGETS = 0xD2,
    AKAO_SET_PITCH = 0xD4,
    AKAO_PITCH_SLIDE_FROM_CURR = 0xD5,
    AKAO_PITCH_SLIDE_BETWEEN_TARGETS = 0xD6,
    AKAO_SET_TEMPO_AND_PITCH = 0xD8,
    AKAO_TEMPO_AND_PITCH_SLIDE_FROM_CURR = 0xD9,
    AKAO_TEMPO_AND_PITCH_SLIDE_BETWEEN_TARGETS = 0xDA,
    AKAO_SET_REVERB_PAN = 0xE0,
    AKAO_SET_REVERB_MUL = 0xE4,
    AKAO_STOP_MUSIC = 0xF0,
    AKAO_STOP_ALL_SOUNDS = 0xF1,
    AKAO_CLEAR_SAVED_MUSIC0 = 0xF2,
    AKAO_CLEAR_SAVED_MUSIC1 = 0xF3,
    AKAO_SAVE_STATE = 0xF4, // of the sound effects
    AKAO_RESTORE_STATE = 0xF5,
    AKAO_PLAY_STREAM = 0xF8,
    AKAO_PLAY_STREAM_REVERB = 0xF9,
    AKAO_STOP_STREAM = 0xFA,
} AkaoCommands;

typedef struct {
    u32 stereoMono;
    u32 activeMask;
    u32 onMask;
    u32 keyedMask;
    u32 offMask;
    u32 activeMaskStored;
    s32 tempo;
    s32 tempoSlideStep;
    u32 tempoUpdate;
    u32 overMask;
    u32 altMask;
    u32 noiseMask;
    u32 reverbMask;
    u32 pitchLfoMask;
    u32 updateFlags;
    s32 reverbMode;
    s32 reverbDepth;
    s32 reverbDepthSlideStep;
    u16 tempoSlideSteps;
    u16 musicId;
    u16 conditionStored;
    u16 condition;
    u16 reverbDepthSlideSteps;
    u16 noiseClock;
    u16 pauseMusic; // set by the sequence, the music is paused after the tick
    u16 beatsPerMeasure;
    u16 beatCur;
    u16 ticksPerBeat;
    u16 tickCur;
    u16 measureNumber;
} AkaoChannelConfig;

typedef struct {
    u32 activeMask;
    u32 onMask;
    u32 keyedMask;
    u32 offMask;
    u32 activeMaskStored;
    u32 tempo;
    s32 pad0;
    u32 tempoUpdate;
    u32 noiseMask;
    u32 reverbMask;
    u32 pitchLfoMask;
    u16 pad1;
    u16 noiseClock;
} AkaoSoundConfig;

// Arrays on purpose: `cfg->field` addresses the field directly, `cfg[0].field` keeps its address in a register.
AkaoChannelConfig g_AkaoBgmLanes[2];
AkaoChannelConfig g_AkaoPrevBgmLanes[2];
AkaoSoundConfig g_AkaoSfxLanes[1];

#endif // AKAO_H

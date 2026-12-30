#ifndef AKAO_PRIVATE_H
#define AKAO_PRIVATE_H

#include "common.h"
#include "game.h"
#include "libspu.h"
#include "akao.h"

#define AKAO_INSTR_COUNT 0x80
#define AKAO_INSTR_DEFAULT 20  // of the music, before the sequence picks one
#define AKAO_INSTR2_FIRST 0x35 // first instrument owned by INSTR2
#define AKAO_NUM_VOICES 24
#define AKAO_FIRST_SFX_VOICE 16 // sound effects take the last voices from the music
#define AKAO_NUM_SFX_VOICES 8
#define AKAO_VOICES_ODD 0xAAAAAA
#define AKAO_VOICES_EVEN 0x555555
#define AKAO_STREAM_VOICE 16 // streamed sound, left and right

#define AKAO_VOICES_ALL 0xFFFFFF
#define AKAO_VOICES_SFX 0xFF0000
#define AKAO_VOICES_SLOT_0 0x030000
#define AKAO_VOICES_SLOT_1 0x0C0000
#define AKAO_VOICES_SLOT_2 0x300000
#define AKAO_VOICES_MENU 0xC00000 // slot 3

#define AKAO_MUSIC_SIZE 0x3000 // longest sequence
#define AKAO_SOUND_ID_MASK 0x3FF
#define AKAO_NO_SEQUENCE 0xFFFF
#define AKAO_EFFECTS_SEQ 0x1000 // the sequences follow the offsets
#define AKAO_FADE_FULL 0x7F8000 // 127.5 in 16.16 fixed point
#define AKAO_TIMER_TARGET 17361 // root counter 2 ticks per sequencer update

// SPU memory: the stream plays from two blocks, one is refilled while the other is heard.
#define AKAO_SPU_DEFAULT_SOUND 0x76FE0
#define AKAO_SPU_STREAM 0x77000
#define AKAO_STREAM_BLOCK 0x1000

// g_AkaoStreamFormat, the pitch is in the upper half
#define AKAO_STREAM_STEREO 0x1
#define AKAO_STREAM_LOOP 0x2

// AkaoChannel.length: ticks to the next note and to key off
#define AKAO_LENGTH(note, keyOff) (((keyOff) << 8) | (note))

// 16.16 fixed point volume
typedef union {
    s32 value;
    struct {
        s16 lo;
        s16 hi;
    } i;
} AkaoCdVol; /* size = 0x4 */

typedef struct {
    u32 voice_id;
    u32 mask;
    u32 addr;
    u32 loop_addr;
    s32 a_mode;
    s32 s_mode;
    s32 r_mode;
    u16 pitch;
    u16 ar;
    u16 dr;
    u16 sl;
    s16 sr;
    u16 rr;
    s16 vol_l;
    s16 vol_r;
} AkaoVoiceAttr; /* size = 0x2C */

typedef struct {
    u32 addr;
    u32 loopAddr;
    u8 ar;
    u8 dr;
    u8 sl;
    u8 sr;
    u8 rr;
    u8 aMode;
    u8 sMode;
    u8 rMode;
    s32 pitch[12];
} AkaoInstrument;

typedef struct {
    u8 instrument;
    u8 key;
    u8 volume[2]; // little endian, unaligned
    u8 pan;
} AkaoDrumKey;

// One sequence channel. Slides count down their steps, delays and rates have a reload value and a current one.
typedef struct {
    u8* akaoSequencePointer;
    u8* loopPoint[4];
    AkaoDrumKey* drumKeys;
    s16* vibratoWave;
    s16* tremoloWave;
    s16* panLfoWave;
    u32 overlayChannelId;
    s32 alternativeVoice; // of a sound effect: its own voice
    u32 volumeMultiplier;
    u32 basePitch;
    s32 pitchSlide;
    u32 updateFlags;
    u32 pitchMulSound;
    s32 pitchMulSoundSlideStep;
    s32 volumeLevel;
    s32 volSlideStep;
    s32 pitchSlideStep;
    u32 sfxTicks; // ticks since the sound started
    u16 playingType;
    u16 length; // low 8bit: ticks to next note, high: ticks to key off
    u16 currentInstrument;
    u16 pitchMulSoundSlideSteps;
    u16 volSlideSteps;
    u16 volBalanceSlideSteps;
    u16 volPan;
    u16 volPanSlideSteps;
    u16 pitchSlideStepsCur;
    u16 octave;
    u16 pitchSlideSteps;
    u16 keyStored;
    u16 portamentoSteps;
    u16 sfxMask;
    u16 pad0;
    u16 vibratoDelay;
    u16 vibratoDelayCur;
    u16 vibratoRate;
    u16 vibratoRateCur;
    u16 vibratoType;
    u16 vibratoBase;
    u16 vibratoDepth;
    u16 vibratoDepthSlideSteps;
    s16 vibratoDepthSlideStep;
    u16 pad1;
    u16 tremoloDelay;
    u16 tremoloDelayCur;
    u16 tremoloRate;
    u16 tremoloRateCur;
    u16 tremoloType;
    u16 tremoloDepth;
    u16 tremoloDepthSlideSteps;
    s16 tremoloDepthSlideStep;
    u16 pad2;
    u16 panLfoRate;
    u16 panLfoRateCur;
    u16 panLfoType;
    u16 panLfoDepth;
    u16 panLfoDepthSlideSteps;
    s16 panLfoDepthSlideStep;
    u16 noiseSwitchDelay;
    u16 pitchLfoSwitchDelay;
    u8 pad3[0x10];
    u16 loopId;
    u16 loopTimes[4];
    s16 lengthStored;
    s16 lengthFixed;
    s16 volBalance; // music: share of the overlay voice, sound effects: volume of the slot
    s16 volBalanceSlideStep;
    s16 volPanSlideStep;
    u16 transpose;
    s16 fineTuning;
    u16 key;
    s16 keyAdd;
    u16 transposeStored;
    s16 vibratoPitch;
    s16 tremoloVol;
    s16 panLfoVol;
    AkaoVoiceAttr voiceAttr;
} AkaoChannel;

typedef void (*AkaoCommandHandler)();
extern AkaoCommandHandler g_AkaoCommandHandler[0x100];
extern u8 g_AkaoOpcodeLength[0x60];
extern u8 g_AkaoOpcodeSize[0x100];
extern void (*g_AkaoOpcodeHandler[96])();
extern u16 g_AkaoLengthTable[11];
extern u8 g_AkaoDummyStopSequence[];
extern s16 g_AkaoLeftVolumeTable[0x100];
extern s16 g_AkaoRightVolumeTable[0x100];

extern s16* g_AkaoWaveTableKey[0x10];
extern u8 g_AkaoDefaultSound[0x20];

extern u32 g_AkaoSoundEvent;
extern s32 g_AkaoStreamMask;
u32 g_AkaoStreamLoopSize;
u32 g_AkaoStreamFormat;
// Global music multipliers, 16.16 fixed point: SlideStep is added on every slide tick while SlideSteps lasts.
s32 g_AkaoPitchMulMusicSlideStep;
s32 g_AkaoVolMulMusicSlideStep;
s32 g_AkaoTempoMulMusicSlideStep;
extern s16 g_AkaoPitchMulMusicSlideSteps;
extern s16 g_AkaoVolMulMusicSlideSteps;
extern s16 g_AkaoTempoMulMusicSlideSteps;
extern s32 g_AkaoVolMulMusic;
extern u16 g_AkaoReverbPan;
extern u16* g_AkaoEffectsAll; // offsets of the two sequences of every sound
extern u8* g_AkaoEffectsAllSeq;
extern s32 g_AkaoMutex; // a command is being queued
s32 g_AkaoStreamVol;
s32 g_AkaoStreamPan;
s32 g_AkaoCdVolSlideStep;
extern u16 g_AkaoReverbMul;
extern u16 g_AkaoCdVolSlideSteps;

extern AkaoCdVol g_AkaoCdVol;
extern u32 g_AkaoMuteMusicMask;
u8* g_AkaoStreamSrc;
extern s32 g_AkaoPitchMulMusic;
extern s32 g_AkaoTempoMulMusic;
extern s32 g_AkaoControlFlags;
u8* g_AkaoStreamLoopSrc;
u32 g_AkaoStreamRemainingBytes;
extern s32 g_AkaoCommandQueueCount; // commands waiting in the queue
AkaoVoiceAttr g_AkaoVoiceAttr;
u16 g_AkaoMusicFadeSteps; // steps from one voice to the next in a crossfade
AkaoChannel g_AkaoSavedChannels[2][AKAO_NUM_VOICES];
#define g_AkaoSavedChannels0 g_AkaoSavedChannels[0]
#define g_AkaoSavedChannels1 g_AkaoSavedChannels[1]
AkaoCmd g_AkaoCommandQueue[32];
s32 g_AkaoMusicBuffer[6144];
u8 g_AkaoEffectsBuffer[0xC800];
AkaoChannel g_Channels[AKAO_NUM_VOICES * 2 + AKAO_NUM_SFX_VOICES]; // two sets for music, then the sound effects
// The stream takes these two voices.
#define g_AkaoStreamVoice16UpdateMask g_Channels[AKAO_STREAM_VOICE].voiceAttr.mask
#define g_AkaoStreamVoice17UpdateMask g_Channels[AKAO_STREAM_VOICE + 1].voiceAttr.mask
s32 g_AkaoMusicSlot; // Set of g_Channels being sequenced, 0 = first set, 1 = second set

// Integer part of a 16.16 fixed point value, and the low byte of it.
#define FIXED_HI(x) (*((u16*)&(x) + 1))
#define FIXED_U8(x) (*((u8*)&(x) + 2))
SpuReverbAttr g_ReverbAttr;
SpuCommonAttr g_SpuCommonAttr;

// Fade of one hardware voice from the old song to the new one.
typedef struct {
    s32 volume; // 16.16 fixed point, 0 to AKAO_FADE_FULL
    s32 volumeStep;
    u16 steps; // left in the fade, 0 when idle
    s16 pad;
} AkaoCrossfade;
AkaoCrossfade g_AkaoCrossfade[AKAO_NUM_VOICES];

extern s32 g_Channel2VoiceMask; // hardware voices lent to the second music slot
extern u16 g_AkaoLastHcount;    // VSync(1) horizontal count at the previous AkaoMain

AkaoInstrument g_AkaoInstrument[AKAO_INSTR_COUNT];
u8 g_AkaoSpuMallocRec[SPU_MALLOC_RECSIZ * (4 + 1)];
extern s32 g_AkaoUpdateTimeTotal;
extern u16 g_AkaoSlideTick;

// Voice setup and SPU updates
void AkaoUpdateChannelParamsToSpu(s32 voiceIdx, AkaoVoiceAttr* attr);
void AkaoUpdateNoiseVoices(void);
void AkaoUpdateReverbVoices(void);
void AkaoUpdatePitchLfoVoices(void);
void AkaoInstrInit(AkaoChannel* channel, u16 instrument);
void AkaoStreamInit(AkaoCmd* cmd);

// Sequencer
void AkaoOp_A0_FinishChannel(AkaoChannel* track, AkaoChannelConfig* config, u32 mask);
void AkaoMainUpdate(void);
void AkaoExecuteSequence(AkaoChannel* channel, AkaoChannelConfig* config, u32 mask);
u8 AkaoGetNextNote(AkaoChannel* channel);
s32 AkaoMain(void);

#endif

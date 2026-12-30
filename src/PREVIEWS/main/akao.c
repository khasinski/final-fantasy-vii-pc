//! PSYQ=3.3 CC1=2.6.3 G=8 COMM=true

#include "main/akao_private.h"
#include <kernel.h>
#include <libapi.h>
#include <libetc.h>

#define AKAO_HCOUNT_PER_TICK 66 // scanlines per sequencer update
#define AKAO_MAX_TICKS 8
#define AKAO_INSTR_SOUND 5 // of the sound effects, before the sequence picks one

#define READ_S8(addr) ((s8)(*(addr)++))
#define READ_S16(addr) ((s16)(*(addr)++ | (*(addr)++ << 8)))

s32 g_AkaoUpdateTimes[4] = {0, 0, 0, 0}; // root counter 2 ticks taken by the last four calls of AkaoMain

static void AkaoStreamStop(void) {
    SpuSetTransferCallback(NULL);
    SpuSetIRQ(SPU_OFF);
    SpuSetIRQCallback(NULL);
    SpuSetKey(SPU_OFF, g_AkaoStreamMask);
    if (g_AkaoStreamMask & (1 << AKAO_STREAM_VOICE)) {
        g_AkaoStreamVoice16UpdateMask = AKAO_UPDATE_SPU_ALL;
    }
    if (g_AkaoStreamMask & (2 << AKAO_STREAM_VOICE)) {
        g_AkaoStreamVoice17UpdateMask = AKAO_UPDATE_SPU_ALL;
    }
    g_AkaoStreamMask = 0;
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
    AkaoUpdateNoiseVoices();
}

static void SetReverbMode(s32 inReverbMode) {
    AkaoStreamStop();
    SpuGetReverbModeParam(&g_ReverbAttr);
    if (g_ReverbAttr.mode != inReverbMode) {
        g_AkaoBgmLanes[0].reverbMode = inReverbMode;
        SpuSetReverb(SPU_OFF);
        g_ReverbAttr.mode = inReverbMode | SPU_REV_MODE_CLEAR_WA;
        g_ReverbAttr.mask = SPU_REV_MODE;
        SpuSetReverbModeParam(&g_ReverbAttr);
        SpuSetReverb(SPU_ON);
    }
}

// Only whole words: up to 3 bytes at the end of other sizes are left out.
static void AkaoCopyMusic(s32* src, u32 size) {
    s32* dst;
    u32 nwords;

    nwords = size >> 2;
    dst = g_AkaoMusicBuffer;
    while (nwords) {
        nwords -= 1;
        *dst++ = *src++;
    }
}

static void AkaoExecuteCommandsQueue(void);

static void SoundChannelInit(AkaoChannel* channel, u8* seqData) {
    channel->akaoSequencePointer = seqData;
    channel->volumeMultiplier = 0x78;
    AkaoInstrInit(channel, AKAO_INSTR_SOUND);
    channel->octave = 2;
    channel->fineTuning = 0;
    channel->transpose = 0;
    channel->portamentoSteps = 0;
    channel->pitchSlide = 0;
    channel->keyAdd = 0;
    channel->lengthFixed = 0;
    channel->lengthStored = 0;
    channel->pitchSlideStepsCur = 0;
    channel->volumeLevel = 100 << 23;
    channel->volSlideSteps = 0;
    channel->updateFlags = 0;
    channel->loopId = 0;
    channel->sfxMask = 0;
    channel->panLfoVol = 0;
    channel->panLfoDepth = 0;
    channel->tremoloDepth = 0;
    channel->vibratoDepth = 0;
    channel->panLfoDepthSlideSteps = 0;
    channel->tremoloDepthSlideSteps = 0;
    channel->vibratoDepthSlideSteps = 0;
    channel->pitchLfoSwitchDelay = 0;
    channel->noiseSwitchDelay = 0;
}

// Starts the song in the music buffer: a mask of its channels, then the offset of every sequence.
void AkaoMusicChannelsInit(void) {
    AkaoChannel* channel;
    s32 active;
    s32 bit;
    u16* offsets;
    u16 offset;
    s32 stored;

    offsets = (u16*)g_AkaoMusicBuffer;
    active = *(s32*)offsets & AKAO_VOICES_ALL;
    offsets += sizeof(s32) / sizeof(*offsets);
    channel = g_Channels;
    g_AkaoBgmLanes->offMask |= AKAO_VOICES_ALL;
    g_AkaoBgmLanes->activeMask = active;
    bit = 1;
    while (active) {
        if (active & bit) {
            offset = *offsets++;
            active ^= bit;
            channel->akaoSequencePointer = (u8*)offsets + offset;
            channel->length = AKAO_LENGTH(3, 1);
            channel->volumeMultiplier = AKAO_VOL_MAX;
            AkaoInstrInit(channel, AKAO_INSTR_DEFAULT);
            channel->volumeLevel = 0x3FFF0000;
            channel->volBalance = 0x4000;
            channel->volPan = AKAO_PAN_CENTER << 8;
            channel->drumKeys = (AkaoDrumKey*)g_AkaoMusicBuffer;
            channel->fineTuning = 0;
            channel->transpose = 0;
            channel->pitchSlide = 0;
            channel->keyAdd = 0;
            channel->pitchSlideStepsCur = 0;
            channel->portamentoSteps = 0;
            channel->lengthFixed = 0;
            channel->lengthStored = 0;
            channel->volBalanceSlideSteps = 0;
            channel->volSlideSteps = 0;
            channel->volPanSlideSteps = 0;
            channel->portamentoSteps = 0; // stored twice in the original
            channel->updateFlags = 0;
            channel->loopId = 0;
            channel->sfxMask = 0;
            channel->panLfoVol = 0;
            channel->panLfoDepth = 0;
            channel->tremoloDepth = 0;
            channel->vibratoDepth = 0;
            channel->panLfoDepthSlideSteps = 0;
            channel->tremoloDepthSlideSteps = 0;
            channel->vibratoDepthSlideSteps = 0;
            channel->pitchLfoSwitchDelay = 0;
            channel->noiseSwitchDelay = 0;
        }
        channel++;
        bit <<= 1;
    }
    g_AkaoBgmLanes->tempo = 0xFFFF0000;
    g_AkaoBgmLanes->tempoUpdate = 1;
    g_AkaoBgmLanes->tempoSlideSteps = 0;
    g_AkaoBgmLanes->reverbDepth = 0;
    g_AkaoBgmLanes->reverbDepthSlideSteps = 0;
    g_AkaoBgmLanes[0].reverbDepthSlideStep = 0;
    g_AkaoBgmLanes->updateFlags = 0;
    g_AkaoBgmLanes->tickCur = 0;
    g_AkaoBgmLanes->ticksPerBeat = 0;
    g_AkaoBgmLanes->beatCur = 0;
    g_AkaoBgmLanes->measureNumber = 0;
    g_AkaoBgmLanes[0].noiseMask = 0;
    g_AkaoBgmLanes[0].reverbMask = 0;
    g_AkaoBgmLanes[0].pitchLfoMask = 0;
    g_AkaoBgmLanes[0].condition = 0;
    g_AkaoBgmLanes[0].conditionStored = 0;
    g_AkaoBgmLanes->pauseMusic = 0;
    g_AkaoBgmLanes->keyedMask = 0;
    g_AkaoBgmLanes->onMask = 0;
    g_AkaoBgmLanes->altMask = 0;
    g_AkaoBgmLanes->overMask = 0;
    if (g_AkaoControlFlags & AKAO_CONTROL_PAUSE_MUSIC_UPDATE) {
        stored = g_AkaoBgmLanes->activeMask;
        g_AkaoBgmLanes->activeMask = 0;
        g_AkaoBgmLanes->activeMaskStored = stored;
    }
    AkaoUpdateNoiseVoices();
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
}

static void AkaoMusicStopChannels1(void) {
    s32 mask;
    s32 bit;
    AkaoChannel* channel;
    s32 overMask;
    s32 altMask;

    if (g_AkaoBgmLanes->activeMask) {
        channel = g_Channels;
        bit = 1;
        overMask = g_AkaoBgmLanes->overMask;
        altMask = g_AkaoBgmLanes->altMask;
        g_AkaoBgmLanes->altMask = 0;
        g_AkaoBgmLanes->overMask = 0;
        g_AkaoBgmLanes->keyedMask = 0;
        g_AkaoBgmLanes->onMask = 0;
        overMask |= altMask;
        mask = g_AkaoBgmLanes->activeMask;
        mask |= overMask;
        g_AkaoBgmLanes->activeMask = mask;
        g_AkaoBgmLanes->offMask |= mask;
        do {
            if (mask & bit) {
                mask ^= bit;
                channel->length = AKAO_LENGTH(4, 2);
                channel->akaoSequencePointer = g_AkaoDummyStopSequence;
            }
            bit <<= 1;
            channel++;
        } while (mask);
    }
}

void AkaoMusicStopChannels12(void) {
    s32 mask;

    mask = g_AkaoBgmLanes->activeMask;
    if (mask) {
        AkaoChannel* channel;
        s32 bit;
        s32 overMask;
        s32 altMask;

        channel = g_Channels;
        bit = 1;
        overMask = g_AkaoBgmLanes->overMask;
        altMask = g_AkaoBgmLanes->altMask;
        g_AkaoBgmLanes->altMask = 0;
        g_AkaoBgmLanes->overMask = 0;
        g_AkaoBgmLanes->keyedMask = 0;
        g_AkaoBgmLanes->onMask = 0;
        overMask |= altMask;
        mask |= overMask;
        g_AkaoBgmLanes->activeMask = mask;
        g_AkaoBgmLanes->offMask |= mask;
        do {
            if (mask & bit) {
                mask ^= bit;
                channel->length = AKAO_LENGTH(4, 2);
                channel->akaoSequencePointer = g_AkaoDummyStopSequence;
            }
            bit <<= 1;
            channel++;
        } while (mask);
    }
    mask = g_AkaoBgmLanes[1].activeMask;
    if (mask) {
        AkaoChannel* channel;
        s32 bit;
        s32 overMask;
        s32 altMask;

        channel = &g_Channels[AKAO_NUM_VOICES];
        bit = 1;
        overMask = g_AkaoBgmLanes[1].overMask;
        altMask = g_AkaoBgmLanes[1].altMask;
        g_AkaoBgmLanes[1].altMask = 0;
        g_AkaoBgmLanes[1].overMask = 0;
        g_AkaoBgmLanes[1].keyedMask = 0;
        g_AkaoBgmLanes[1].onMask = 0;
        overMask |= altMask;
        mask |= overMask;
        g_AkaoBgmLanes[1].activeMask = mask;
        g_AkaoBgmLanes[1].offMask |= mask;
        do {
            if (mask & bit) {
                mask ^= bit;
                channel->length = AKAO_LENGTH(4, 2);
                channel->akaoSequencePointer = g_AkaoDummyStopSequence;
            }
            bit <<= 1;
            channel++;
        } while (mask);
    }
}

// Starts a sound of two sequences on the slot whose first channel is channelId.
void AkaoSoundChannelsInit(u16 volPan, s32 channelId, u8* seq1, u8* seq2) {
    AkaoChannel* channel;
    u32 active;
    u32 all;
    u16 id;

    active = 0;
    volPan = (volPan & AKAO_PAN_MAX) << 8;
    id = channelId;
    channel = &g_Channels[id];
    channel[0].length = AKAO_LENGTH(1, 1);
    channel[1].length = AKAO_LENGTH(1, 1);
    channel[0].akaoSequencePointer = g_AkaoDummyStopSequence;
    channel[1].akaoSequencePointer = g_AkaoDummyStopSequence;
    channel[0].playingType = AKAO_SOUND;
    channel[1].playingType = AKAO_SOUND;
    channel[0].sfxTicks = -1;
    channel[1].sfxTicks = -1;
    if (seq1) {
        active = 1;
        SoundChannelInit(channel, seq1);
        channel->volPan = volPan;
        channel->volPanSlideSteps = 0;
    }
    channel++;
    if (seq2) {
        active |= 2;
        SoundChannelInit(channel, seq2);
        channel->volPan = volPan;
        channel->volPanSlideSteps = 0;
    }
    active <<= id - AKAO_SFX_SLOT_0 + AKAO_FIRST_SFX_VOICE;
    all = active | g_AkaoSfxLanes[0].activeMask;
    active = (3 << (id - AKAO_SFX_SLOT_0 + AKAO_FIRST_SFX_VOICE)) & all;
    g_AkaoSfxLanes[0].activeMask = all;
    g_AkaoSfxLanes->offMask |= active;
    active = ~active;
    g_AkaoSfxLanes->onMask &= active;
    g_AkaoSfxLanes->keyedMask &= active;
    g_AkaoSfxLanes->noiseMask &= active;
    g_AkaoSfxLanes->reverbMask &= active;
    g_AkaoSfxLanes->pitchLfoMask &= active;
    if (g_AkaoControlFlags & AKAO_CONTROL_PAUSE_SFX) {
        active = all;
        if (g_Channels[AKAO_SFX_SLOT_3].playingType == AKAO_MENU) {
            g_AkaoSfxLanes[0].activeMask = active & AKAO_VOICES_MENU;
            active &= ~AKAO_VOICES_MENU;
        } else {
            g_AkaoSfxLanes[0].activeMask = 0;
        }
        g_AkaoSfxLanes->activeMaskStored |= active;
    }
    AkaoUpdateNoiseVoices();
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
}

// Menu sounds take slot 3 and go on playing while the other sounds are held.
void AkaoSoundMenuChannelsInit(u8* seq0, u8* seq1) {
    AkaoChannel* channel;
    u32 active;

    active = 0;
    channel = &g_Channels[AKAO_SFX_SLOT_3];
    channel[1].length = channel[0].length = AKAO_LENGTH(1, 1);
    channel[0].akaoSequencePointer = g_AkaoDummyStopSequence;
    channel[1].akaoSequencePointer = g_AkaoDummyStopSequence;
    channel[0].playingType = AKAO_MENU;
    channel[1].playingType = AKAO_MENU;
    channel[0].sfxTicks = -1;
    channel[1].sfxTicks = -1;
    if (seq0) {
        active = 1;
        SoundChannelInit(channel, seq0);
        channel->volPan = AKAO_PAN_CENTER << 8;
        channel->volPanSlideSteps = 0;
    }
    if (seq1) {
        channel = &channel[1];
        active |= 2;
        SoundChannelInit(channel, seq1);
        channel->volPan = AKAO_PAN_CENTER << 8;
        channel->volPanSlideSteps = 0;
    }
    active <<= AKAO_SFX_SLOT_3 - AKAO_SFX_SLOT_0 + AKAO_FIRST_SFX_VOICE;
    g_AkaoSfxLanes[0].activeMask |= active;
    active = AKAO_VOICES_MENU;
    g_AkaoSfxLanes->offMask |= active;
    active = ~active;
    g_AkaoSfxLanes->onMask &= active;
    g_AkaoSfxLanes->keyedMask &= active;
    g_AkaoSfxLanes->noiseMask &= active;
    g_AkaoSfxLanes->reverbMask &= active;
    g_AkaoSfxLanes->pitchLfoMask &= active;
    AkaoUpdateNoiseVoices();
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
    g_AkaoSfxLanes->activeMaskStored &= active;
}

// Stops all sound effects but the menu ones.
void AkaoSoundChannelsStop(void) {
    AkaoChannel* channel;
    u16 i;

    for (channel = &g_Channels[AKAO_SFX_SLOT_0], i = AKAO_SFX_SLOT_0; i < AKAO_SFX_SLOT_0 + AKAO_NUM_SFX_VOICES;
         i++, channel++) {
        if (channel->playingType != AKAO_MENU) {
            channel->length = AKAO_LENGTH(4, 2);
            channel->akaoSequencePointer = g_AkaoDummyStopSequence;
        }
    }
    if (g_Channels[AKAO_SFX_SLOT_3].playingType == AKAO_MENU) {
        g_AkaoSfxLanes->onMask &= AKAO_VOICES_MENU;
        g_AkaoSfxLanes->keyedMask &= AKAO_VOICES_MENU;
        //! @bug should be |: the keys only go off two ticks later, with the length set above
        g_AkaoSfxLanes->offMask = g_AkaoSfxLanes->offMask & (~AKAO_VOICES_MENU & g_AkaoSfxLanes->activeMask);
    } else {
        g_AkaoSfxLanes->offMask = g_AkaoSfxLanes->activeMask;
        g_AkaoSfxLanes->onMask = 0;
        g_AkaoSfxLanes->keyedMask = 0;
    }
}

// Stops what plays on the slots a command is about to use. voice is the first voice of the last of them, counted from
// AKAO_FIRST_SFX_VOICE; the others come before it.
void AkaoSoundChannelsClear(u16 voice, s32 slots) {
    AkaoChannel* channel;
    u16 i;

    channel = &g_Channels[AKAO_SFX_SLOT_0 + voice + 1];
    i = slots * 2;
    switch (slots & 0xFFFF) {
    case 1:
        g_AkaoSfxLanes->onMask &= ~(3 << (voice + AKAO_FIRST_SFX_VOICE));
        g_AkaoSfxLanes->keyedMask &= ~(3 << (voice + AKAO_FIRST_SFX_VOICE));
        g_AkaoSfxLanes->offMask |= (3 << (voice + AKAO_FIRST_SFX_VOICE));
        break;
    case 2:
        g_AkaoSfxLanes->onMask &= ~(AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        g_AkaoSfxLanes->keyedMask &= ~(AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        g_AkaoSfxLanes->offMask |= (AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        break;
    case 3:
        g_AkaoSfxLanes->onMask &= ~(AKAO_VOICES_SLOT_0 | AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        g_AkaoSfxLanes->keyedMask &= ~(AKAO_VOICES_SLOT_0 | AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        g_AkaoSfxLanes->offMask |= (AKAO_VOICES_SLOT_0 | AKAO_VOICES_SLOT_1 | AKAO_VOICES_SLOT_2);
        break;
    case 4:
        g_AkaoSfxLanes->onMask &= ~AKAO_VOICES_SFX;
        g_AkaoSfxLanes->keyedMask &= ~AKAO_VOICES_SFX;
        g_AkaoSfxLanes->offMask |= AKAO_VOICES_SFX;
        break;
    }
    while (i) {
        channel->length = AKAO_LENGTH(4, 2);
        channel->akaoSequencePointer = g_AkaoDummyStopSequence;
        i--;
        channel--;
    }
}

// Every sound effect is a pair of sequences, either of which may be missing.
static void AkaoSoundGetSequence(u8** outSeq0, u8** outSeq1, u16 soundId) {
    u16 idx;
    u8* seq0;
    u8* seq1;
    u16 offset0;
    u16 offset1;

    idx = (soundId & AKAO_SOUND_ID_MASK) * 2;
    offset0 = g_AkaoEffectsAll[idx];
    if (offset0 != AKAO_NO_SEQUENCE) {
        seq0 = g_AkaoEffectsAllSeq + offset0;
    } else {
        seq0 = NULL;
    }
    *outSeq0 = seq0;
    idx = idx + 1;
    offset1 = g_AkaoEffectsAll[idx];
    if (offset1 != AKAO_NO_SEQUENCE) {
        seq1 = g_AkaoEffectsAllSeq + offset1;
    } else {
        seq1 = NULL;
    }
    *outSeq1 = seq1;
}

// Has the volume of every music voice sent to the SPU again.
void AkaoMusicVolUpdate(void) {
    AkaoChannel* channel;
    s32 active;
    s32 mask;

    active = g_AkaoBgmLanes[0].activeMask;
    channel = g_Channels;
    if (active) {
        mask = 1;
        while (active) {
            if (active & mask) {
                active ^= mask;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
            channel++;
            mask <<= 1;
        }
    }
}

// Has the volume of every sound effect voice sent to the SPU again.
void AkaoSoundVolUpdate(void) {
    AkaoChannel* channel;
    u32 active;
    s32 mask;

    active = g_AkaoSfxLanes->activeMask;
    channel = &g_Channels[AKAO_SFX_SLOT_0];
    if (active) {
        mask = 1 << AKAO_FIRST_SFX_VOICE;
        while (active) {
            if (active & mask) {
                active ^= mask;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
            channel++;
            mask <<= 1;
        }
    }
}

// Before the music channels are saved: drops the voices that have finished from the key masks and has the
// others keyed on again.
void AkaoMusicSyncKeyStatus(void) {
    AkaoChannel* channel;
    s32 active;
    s32 bit;
    s32 alt;

    active = (g_AkaoBgmLanes->activeMask | g_AkaoBgmLanes->overMask) & ~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask);
    if (active) {
        bit = 1;
        channel = g_Channels;
        g_AkaoBgmLanes->onMask = g_AkaoBgmLanes->keyedMask;
        while (active) {
            if (active & bit) {
                if (SpuGetKeyStatus(bit) == SPU_ON) {
                    if (channel->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
                        channel->updateFlags |= AKAO_UPDATE_ALT_KEYED;
                    }
                    g_AkaoBgmLanes->onMask |= bit;
                } else if ((channel->updateFlags & (AKAO_UPDATE_ALT_KEYED | AKAO_UPDATE_ALTERNATIVE)) ==
                               (AKAO_UPDATE_ALT_KEYED | AKAO_UPDATE_ALTERNATIVE) &&
                           (~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask) &
                            (alt = 1 << channel->alternativeVoice)) &&
                           SpuGetKeyStatus(alt) == SPU_ON) {
                    g_AkaoBgmLanes->onMask |= bit;
                } else {
                    g_AkaoBgmLanes->onMask &= ~bit;
                    g_AkaoBgmLanes->keyedMask &= ~bit;
                }
                active ^= bit;
            }
            channel++;
            bit <<= 1;
        }
    }
}

static u8 AkaoScanSequenceTerminator(u8** seqPtr);

// Same for the sound effects; those that do not loop are dropped altogether, except the menu ones.
void AkaoSoundSyncKeyStatus(void) {
    AkaoChannel* channel;
    u32 active;
    s32 bit;

    active = g_AkaoSfxLanes->activeMask;
    bit = 1 << AKAO_FIRST_SFX_VOICE;
    if (active) {
        channel = &g_Channels[AKAO_SFX_SLOT_0];
        g_AkaoSfxLanes->onMask = g_AkaoSfxLanes->keyedMask;
        while (active) {
            if (active & bit) {
                if (AkaoScanSequenceTerminator(&channel->akaoSequencePointer) == AKAO_OP_LOOP_RETURN) {
                    if (SpuGetKeyStatus(bit) == SPU_ON) {
                        g_AkaoSfxLanes->onMask |= bit;
                    } else {
                        g_AkaoSfxLanes->onMask &= ~bit;
                        g_AkaoSfxLanes->keyedMask &= ~bit;
                    }
                    channel->voiceAttr.mask = AKAO_UPDATE_SPU_ALL;
                } else if (channel->playingType != AKAO_MENU) {
                    g_AkaoSfxLanes->activeMask &= ~bit;
                    g_AkaoSfxLanes->onMask &= ~bit;
                    g_AkaoSfxLanes->keyedMask &= ~bit;
                }
                active ^= bit;
            }
            channel++;
            bit <<= 1;
        }
    }
}

// Goes on with a saved song where it was left. Its sequences are in the music buffer again. It gets louder over 60
// steps unless the volume is sliding or the songs are crossfading.
void AkaoMusicRestoreChannelsAndConfig(u16 slot) {
    u32* src;
    u32* dst;
    AkaoChannel* channel;
    u32 active;
    s32 bit;
    u16 i;
    u16 j;
    s32 stored;

    g_AkaoBgmLanes->activeMask = g_AkaoPrevBgmLanes[slot].activeMask;
    g_AkaoBgmLanes->onMask = g_AkaoPrevBgmLanes[slot].onMask;
    g_AkaoBgmLanes->keyedMask = g_AkaoPrevBgmLanes[slot].keyedMask;
    g_AkaoBgmLanes->tempo = g_AkaoPrevBgmLanes[slot].tempo;
    g_AkaoBgmLanes->tempoSlideStep = g_AkaoPrevBgmLanes[slot].tempoSlideStep;
    g_AkaoBgmLanes->tempoSlideSteps = g_AkaoPrevBgmLanes[slot].tempoSlideSteps;
    g_AkaoBgmLanes->tempoUpdate = g_AkaoPrevBgmLanes[slot].tempoUpdate;
    g_AkaoBgmLanes->overMask = g_AkaoPrevBgmLanes[slot].overMask;
    g_AkaoBgmLanes->altMask = g_AkaoPrevBgmLanes[slot].altMask;
    g_AkaoBgmLanes->musicId = g_AkaoPrevBgmLanes[slot].musicId;
    g_AkaoBgmLanes->conditionStored = g_AkaoPrevBgmLanes[slot].conditionStored;
    g_AkaoBgmLanes->condition = g_AkaoPrevBgmLanes[slot].condition;
    g_AkaoBgmLanes->reverbDepth = g_AkaoPrevBgmLanes[slot].reverbDepth;
    g_AkaoBgmLanes->reverbDepthSlideStep = g_AkaoPrevBgmLanes[slot].reverbDepthSlideStep;
    g_AkaoBgmLanes->reverbDepthSlideSteps = g_AkaoPrevBgmLanes[slot].reverbDepthSlideSteps;
    g_AkaoBgmLanes->noiseClock = g_AkaoPrevBgmLanes[slot].noiseClock;
    g_AkaoBgmLanes->noiseMask = g_AkaoPrevBgmLanes[slot].noiseMask;
    g_AkaoBgmLanes->reverbMask = g_AkaoPrevBgmLanes[slot].reverbMask;
    g_AkaoBgmLanes->pitchLfoMask = g_AkaoPrevBgmLanes[slot].pitchLfoMask;
    g_AkaoBgmLanes->pauseMusic = g_AkaoPrevBgmLanes[slot].pauseMusic;
    g_AkaoBgmLanes->updateFlags = g_AkaoPrevBgmLanes[slot].updateFlags;
    g_AkaoBgmLanes->beatsPerMeasure = g_AkaoPrevBgmLanes[slot].beatsPerMeasure;
    g_AkaoBgmLanes->beatCur = g_AkaoPrevBgmLanes[slot].beatCur;
    g_AkaoBgmLanes->ticksPerBeat = g_AkaoPrevBgmLanes[slot].ticksPerBeat;
    g_AkaoBgmLanes->tickCur = g_AkaoPrevBgmLanes[slot].tickCur - 2;
    g_AkaoBgmLanes->measureNumber = g_AkaoPrevBgmLanes[slot].measureNumber;
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_REVERB;
    src = (u32*)g_AkaoSavedChannels1;
    if (!slot) {
        src = (u32*)(g_AkaoSavedChannels1 - AKAO_NUM_VOICES); // g_AkaoSavedChannels0
    }
    for (dst = (u32*)g_Channels, i = sizeof(AkaoChannel) * AKAO_NUM_VOICES / 4; i; i--, src++, dst++) {
        *dst = *src;
    }
    active = g_AkaoBgmLanes->activeMask;
    if (active) {
        for (j = AKAO_NUM_VOICES, channel = g_Channels, bit = 1; j; j--, channel++, bit <<= 1) {
            if (!(active & bit)) {
                channel->length = AKAO_LENGTH(4, 2);
                channel->akaoSequencePointer = g_AkaoDummyStopSequence;
            }
        }
    }
    active |= g_AkaoBgmLanes->overMask;
    g_AkaoBgmLanes->offMask = ~g_AkaoBgmLanes->onMask & AKAO_VOICES_ALL;
    channel = g_Channels;
    bit = 1;
    while (active) {
        if (active & bit) {
            active ^= bit;
            channel->length += AKAO_LENGTH(2, 2);
            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_ALL;
        }
        channel++;
        bit <<= 1;
    }
    AkaoUpdateNoiseVoices();
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
    if (g_AkaoVolMulMusicSlideSteps == 0 && g_AkaoCrossfade->steps == 0) {
        g_AkaoVolMulMusicSlideSteps = 60;
        g_AkaoVolMulMusicSlideStep = (g_AkaoVolMulMusic - (10 << 16)) / 60;
        g_AkaoVolMulMusic = 10 << 16;
    }
    g_AkaoPrevBgmLanes[slot].musicId = BGM_NONE;
    if (g_AkaoControlFlags & AKAO_CONTROL_PAUSE_MUSIC_UPDATE) {
        stored = g_AkaoBgmLanes->activeMask;
        g_AkaoBgmLanes->activeMask = 0;
        g_AkaoBgmLanes->activeMaskStored = stored;
    }
}

// Copies the current song with its sequences to the second set of channels and starts to fade it out there. All voices
// get quieter at once, but the last one is silent first and the first one last.
void AkaoMusicCopyChannels1Into2(void) {
    u32* src;
    u32* dst;
    u16 i;
    AkaoChannel* channel;
    u16 remaining;

    for (i = sizeof(AkaoChannel) * AKAO_NUM_VOICES / 4, src = (u32*)g_Channels,
        dst = (u32*)&g_Channels[AKAO_NUM_VOICES];
         i; i--, src++, dst++) {
        *dst = *src;
    }
    for (i = sizeof(AkaoChannelConfig) / 4, src = (u32*)&g_AkaoBgmLanes[0], dst = (u32*)&g_AkaoBgmLanes[1]; i;
         i--, src++, dst++) {
        *dst = *src;
    }
    for (src = (u32*)g_AkaoMusicBuffer, dst = (u32*)&g_AkaoMusicBuffer[AKAO_MUSIC_SIZE / 4], i = AKAO_MUSIC_SIZE / 4; i;
         i--, src++, dst++) {
        *dst = *src;
    }
    for (channel = &g_Channels[AKAO_NUM_VOICES], i = AKAO_NUM_VOICES; i; i--, channel++) {
        channel->akaoSequencePointer += AKAO_MUSIC_SIZE;
        channel->drumKeys = (AkaoDrumKey*)((u8*)channel->drumKeys + AKAO_MUSIC_SIZE);
        channel->loopPoint[0] += AKAO_MUSIC_SIZE;
        channel->loopPoint[1] += AKAO_MUSIC_SIZE;
        channel->loopPoint[2] += AKAO_MUSIC_SIZE;
        channel->loopPoint[3] += AKAO_MUSIC_SIZE;
        channel->overlayChannelId += AKAO_NUM_VOICES;
    }
    for (i = 0, remaining = AKAO_NUM_VOICES; i < AKAO_NUM_VOICES; i++, remaining--) {
        g_AkaoCrossfade[i].volume = AKAO_FADE_FULL;
        g_AkaoCrossfade[i].volumeStep = -(AKAO_FADE_FULL / (g_AkaoMusicFadeSteps * remaining));
        g_AkaoCrossfade[i].steps = remaining * g_AkaoMusicFadeSteps;
    }
    g_Channel2VoiceMask = AKAO_VOICES_ALL;
    g_AkaoControlFlags &= ~AKAO_CONTROL_STATE_SAVED;
}

void AkaoMusicCopyChannelsAndConfig(AkaoChannel* srcChannels, AkaoChannel* dstChannels, AkaoChannelConfig* srcConfig,
                                    AkaoChannelConfig* dstConfig) {
    u32* src = (u32*)srcChannels;
    u32* dst = (u32*)dstChannels;
    u32* src2 = (u32*)srcConfig;
    u32* dst2 = (u32*)dstConfig;
    u16 i;

    for (i = sizeof(AkaoChannel) * AKAO_NUM_VOICES / 4; i; i--, src++, dst++) {
        *dst = *src;
    }
    for (i = sizeof(AkaoChannelConfig) / 4; i; i--, src2++, dst2++) {
        *dst2 = *src2;
    }
}

// Commands, called through g_AkaoCommandHandler

// Resumes the song where it left off if it was saved, starts it from the beginning otherwise. Of the songs it replaces
// only the world map theme is saved.
void AkaoCmd_10_PlayMusic(AkaoCmd* cmd) {
    AkaoCopyMusic((s32*)cmd->params[0], cmd->params[1]);
    if (g_AkaoBgmLanes->musicId == BGM_TA) {
        AkaoMusicSyncKeyStatus();
        AkaoMusicCopyChannelsAndConfig(g_Channels, g_AkaoSavedChannels1, g_AkaoBgmLanes, &g_AkaoPrevBgmLanes[1]);
    }
    AkaoMusicStopChannels1();
    if (g_AkaoPrevBgmLanes[0].musicId && g_AkaoPrevBgmLanes[0].musicId == (u16)cmd->params[2]) {
        AkaoMusicRestoreChannelsAndConfig(0);
    } else if (g_AkaoPrevBgmLanes[1].musicId && g_AkaoPrevBgmLanes[1].musicId == (u16)cmd->params[2]) {
        AkaoMusicRestoreChannelsAndConfig(1);
    } else {
        AkaoMusicChannelsInit();
    }
    g_AkaoBgmLanes->musicId = cmd->params[2];
}

// Saves the current song (the world map theme in slot 1, any other in slot 0) and starts the new one.
void AkaoCmd_14_PlayMusicSaveCurrent(AkaoCmd* cmd) {
    AkaoChannelConfig* channelConfig;

    AkaoCopyMusic((s32*)cmd->params[0], cmd->params[1]);
    AkaoMusicSyncKeyStatus();
    channelConfig = g_AkaoBgmLanes;
    if (g_AkaoBgmLanes[0].musicId) {
        if (g_AkaoBgmLanes[0].musicId == BGM_TA) {
            AkaoMusicCopyChannelsAndConfig(g_Channels, g_AkaoSavedChannels1, channelConfig, &g_AkaoPrevBgmLanes[1]);
        } else {
            AkaoMusicCopyChannelsAndConfig(g_Channels, g_AkaoSavedChannels0, channelConfig, g_AkaoPrevBgmLanes);
        }
    }
    AkaoMusicStopChannels1();
    AkaoMusicChannelsInit();
    g_AkaoBgmLanes[0].musicId = cmd->params[2];
}

// Swaps the current song with the saved one by way of the second set of channels; if the new one was not saved, saves
// the current one and starts the new one from the beginning.
void AkaoCmd_15_PlayMusicSwapSaved(AkaoCmd* cmd) {
    g_AkaoControlFlags &= ~AKAO_CONTROL_STATE_SAVED;
    AkaoCopyMusic((s32*)cmd->params[0], cmd->params[1]);
    AkaoMusicSyncKeyStatus();
    if (g_AkaoPrevBgmLanes[0].musicId == (u16)cmd->params[2]) {
        AkaoMusicCopyChannelsAndConfig(g_Channels, &g_Channels[AKAO_NUM_VOICES], g_AkaoBgmLanes, &g_AkaoBgmLanes[1]);
        AkaoMusicStopChannels1();
        AkaoMusicRestoreChannelsAndConfig(0);
        if (g_AkaoBgmLanes[1].musicId == BGM_TA) {
            AkaoMusicCopyChannelsAndConfig(&g_Channels[AKAO_NUM_VOICES], g_AkaoSavedChannels1, &g_AkaoBgmLanes[1],
                                           &g_AkaoPrevBgmLanes[1]);
        } else {
            AkaoMusicCopyChannelsAndConfig(&g_Channels[AKAO_NUM_VOICES], g_AkaoSavedChannels0, &g_AkaoBgmLanes[1],
                                           g_AkaoPrevBgmLanes);
        }
    } else if (g_AkaoPrevBgmLanes[1].musicId == (u16)cmd->params[2]) {
        AkaoMusicCopyChannelsAndConfig(g_Channels, &g_Channels[AKAO_NUM_VOICES], g_AkaoBgmLanes, &g_AkaoBgmLanes[1]);
        AkaoMusicStopChannels1();
        AkaoMusicRestoreChannelsAndConfig(1);
        if (g_AkaoBgmLanes[1].musicId == BGM_TA) {
            AkaoMusicCopyChannelsAndConfig(&g_Channels[AKAO_NUM_VOICES], g_AkaoSavedChannels1, &g_AkaoBgmLanes[1],
                                           &g_AkaoPrevBgmLanes[1]);
        } else {
            AkaoMusicCopyChannelsAndConfig(&g_Channels[AKAO_NUM_VOICES], g_AkaoSavedChannels0, &g_AkaoBgmLanes[1],
                                           g_AkaoPrevBgmLanes);
        }
    } else {
        if (g_AkaoBgmLanes->musicId) {
            if (g_AkaoBgmLanes->musicId == BGM_TA) {
                AkaoMusicCopyChannelsAndConfig(g_Channels, g_AkaoSavedChannels1, g_AkaoBgmLanes,
                                               &g_AkaoPrevBgmLanes[1]);
            } else {
                AkaoMusicCopyChannelsAndConfig(g_Channels, g_AkaoSavedChannels0, g_AkaoBgmLanes, g_AkaoPrevBgmLanes);
            }
        }
        AkaoMusicStopChannels1();
        AkaoMusicChannelsInit();
    }
    g_AkaoBgmLanes[1].altMask = 0;
    g_AkaoBgmLanes[1].overMask = 0;
    g_AkaoBgmLanes[1].activeMask = 0;
    g_AkaoBgmLanes->musicId = cmd->params[2];
}

// Crossfades to the new song: from the last voice to the first, one every params[3] steps, 16 by default.
void AkaoCmd_18_FadePlayMusic(AkaoCmd* cmd) {
    if (g_AkaoBgmLanes[0].musicId) {
        g_AkaoMusicFadeSteps = cmd->params[3] ? cmd->params[3] : 0x10;
        AkaoMusicCopyChannels1Into2();
    }
    AkaoCmd_10_PlayMusic(cmd);
}

void AkaoCmd_19_FadePlayMusicSaveCurrent(AkaoCmd* cmd) {
    if (g_AkaoBgmLanes[0].musicId) {
        g_AkaoMusicFadeSteps = cmd->params[3] ? cmd->params[3] : 0x10;
        AkaoMusicCopyChannels1Into2();
    }
    AkaoCmd_14_PlayMusicSaveCurrent(cmd);
}

// Plays the sequences at params[0] and params[1] instead of a sound effect number.
void AkaoCmd_34_PlayDirect(AkaoCmd* cmd) {
    AkaoSoundChannelsClear(4, 1);
    AkaoSoundChannelsInit(AKAO_PAN_CENTER, AKAO_SFX_SLOT_2, (u8*)cmd->params[0], (u8*)cmd->params[1]);
}

void AkaoCmd_21_PlayTwoSounds(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(4, 2);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_1, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[2]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_2, seq0, seq1);
}

void AkaoCmd_22_PlayThreeSounds(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(4, 3);
    AkaoStreamStop();
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_0, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[2]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_1, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[3]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_2, seq0, seq1);
}

void AkaoCmd_23_PlayFourSounds(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(6, 4);
    AkaoStreamStop();
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_0, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[2]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_1, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[3]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_2, seq0, seq1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[4]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_3, seq0, seq1);
}

void AkaoCmd_30_PlayMenuSound(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(6, 1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[0]);
    AkaoSoundMenuChannelsInit(seq0, seq1);
}

void AkaoCmd_20_PlaySound(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(4, 1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_2, seq0, seq1);
}

void AkaoCmd_29_PlaySlot1(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(2, 1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_1, seq0, seq1);
}

void AkaoCmd_2A_PlaySlot0(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(0, 1);
    AkaoStreamStop();
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_0, seq0, seq1);
}

void AkaoCmd_2B_PlaySlot3(AkaoCmd* cmd) {
    u8* seq0;
    u8* seq1;

    AkaoSoundChannelsClear(6, 1);
    AkaoSoundGetSequence(&seq0, &seq1, cmd->params[1]);
    AkaoSoundChannelsInit(cmd->params[0], AKAO_SFX_SLOT_3, seq0, seq1);
}

void AkaoCmd_C0_VolumeSet(AkaoCmd* cmd) {
    g_AkaoVolMulMusicSlideSteps = 0;
    g_AkaoVolMulMusic = (cmd->params[0] & AKAO_VOL_MAX) << 16;
    AkaoMusicVolUpdate();
}

void AkaoCmd_C1_VolSlideFromCurr(AkaoCmd* cmd) {
    s32 steps;
    s32 effectiveSteps;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    g_AkaoVolMulMusicSlideSteps = effectiveSteps;
    g_AkaoVolMulMusicSlideStep = ((((s32)cmd->params[1] & AKAO_VOL_MAX) << 16) - g_AkaoVolMulMusic) / effectiveSteps;
    AkaoMusicVolUpdate();
}

void AkaoCmd_C2_VolSlideBetweenTargets(AkaoCmd* cmd) {
    s32 startVol;
    s32 effectiveSteps;
    s32 targetVol;
    s32 steps;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    targetVol = (cmd->params[2] & AKAO_VOL_MAX) << 16;
    startVol = (cmd->params[1] & AKAO_VOL_MAX) << 16;
    g_AkaoVolMulMusicSlideSteps = effectiveSteps;
    g_AkaoVolMulMusic = startVol;
    g_AkaoVolMulMusicSlideStep = (targetVol - startVol) / effectiveSteps;
    AkaoMusicVolUpdate();
}

static void AkaoUpdateCdVolume(void);

void AkaoCmd_C8_SetCdVol(AkaoCmd* cmd) {
    g_AkaoCdVolSlideSteps = 0;
    g_AkaoCdVol.value = (u16)cmd->params[0] << 16;
    AkaoUpdateCdVolume();
}

void AkaoCmd_C9_CdVolSlideFromCurr(AkaoCmd* cmd) {
    s32 steps;
    s32 effectiveSteps;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    g_AkaoCdVolSlideSteps = effectiveSteps;
    g_AkaoCdVolSlideStep = (((u16)cmd->params[1] << 16) - g_AkaoCdVol.value) / effectiveSteps;
}

void AkaoCmd_CA_CdVolSlideBetweenTargets(AkaoCmd* cmd) {
    s32 steps;
    s32 effectiveSteps;
    s32 targetVol;
    s32 startVol;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    targetVol = (u16)cmd->params[2] << 16;
    startVol = (u16)cmd->params[1] << 16;
    g_AkaoCdVolSlideSteps = effectiveSteps;
    g_AkaoCdVol.value = startVol;
    g_AkaoCdVolSlideStep = (targetVol - startVol) / effectiveSteps;
}

static void AkaoSoundChannelSetVolBalance(AkaoCmd* cmd, AkaoChannel* channels) {
    u16 balance = cmd->params[0];

    channels[0].volBalanceSlideSteps = channels[1].volBalanceSlideSteps = 0;
    channels[0].volBalance = channels[1].volBalance = (balance & AKAO_VOL_MAX) << 8;
    channels[0].voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
    channels[1].voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoSoundChannelSlideVolBalance(AkaoCmd* cmd, AkaoChannel* channels) {
    s16 steps;

    steps = 1;
    if (cmd->params[0]) {
        steps = cmd->params[0];
    }
    channels[0].volBalanceSlideStep = (s16)(((cmd->params[1] & AKAO_VOL_MAX) << 8) - channels[0].volBalance) / steps;
    channels[1].volBalanceSlideStep = (s16)(((cmd->params[1] & AKAO_VOL_MAX) << 8) - channels[1].volBalance) / steps;
    channels[1].volBalanceSlideSteps = steps;
    channels[0].volBalanceSlideSteps = steps;
}

void AkaoCmd_B8_SetAllVolBalance(AkaoCmd* cmd) {
    AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_B9_SlideAllVolBalance(AkaoCmd* cmd) {
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_A0_SetVolBalanceSlot2(AkaoCmd* cmd) { AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_2]); }

void AkaoCmd_A4_SlideVolBalanceSlot2(AkaoCmd* cmd) {
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
}

void AkaoCmd_A1_SetVolBalanceSlot1(AkaoCmd* cmd) { AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_1]); }

void AkaoCmd_A5_SlideVolBalanceSlot1(AkaoCmd* cmd) {
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
}

void AkaoCmd_A2_SetVolBalanceSlot0(AkaoCmd* cmd) { AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_0]); }

void AkaoCmd_A6_SlideVolBalanceSlot0(AkaoCmd* cmd) {
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_A3_SetVolBalanceSlot3(AkaoCmd* cmd) { AkaoSoundChannelSetVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_3]); }

void AkaoCmd_A7_SlideVolBalanceSlot3(AkaoCmd* cmd) {
    AkaoSoundChannelSlideVolBalance(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
}

static void AkaoSoundChannelSetPan(AkaoCmd* cmd, AkaoChannel* channels) {
    u16 pan = cmd->params[0];

    channels[0].volPanSlideSteps = channels[1].volPanSlideSteps = 0;
    channels[0].volPan = channels[1].volPan = (pan & AKAO_PAN_MAX) << 8;
    channels[0].voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
    channels[1].voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoSoundChannelSlidePan(AkaoCmd* cmd, AkaoChannel* channels) {
    s16 steps;

    steps = 1;
    if (cmd->params[0]) {
        steps = cmd->params[0];
    }
    channels[0].volPanSlideStep = (s16)(((cmd->params[1] & AKAO_PAN_MAX) << 8) - channels[0].volPan) / steps;
    channels[1].volPanSlideStep = (s16)(((cmd->params[1] & AKAO_PAN_MAX) << 8) - channels[1].volPan) / steps;
    channels[1].volPanSlideSteps = steps;
    channels[0].volPanSlideSteps = steps;
}

void AkaoCmd_BA_SetAllPan(AkaoCmd* cmd) {
    AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_BB_SlideAllPan(AkaoCmd* cmd) {
    AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_A8_SetPanSlot2(AkaoCmd* cmd) { AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_2]); }

void AkaoCmd_AC_SlidePanSlot2(AkaoCmd* cmd) { AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_2]); }

void AkaoCmd_A9_SetPanSlot1(AkaoCmd* cmd) { AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_1]); }

void AkaoCmd_AD_SlidePanSlot1(AkaoCmd* cmd) { AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_1]); }

void AkaoCmd_AA_SetPanSlot0(AkaoCmd* cmd) { AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_0]); }

void AkaoCmd_AE_SlidePanSlot0(AkaoCmd* cmd) { AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_0]); }

void AkaoCmd_AB_SetPanSlot3(AkaoCmd* cmd) { AkaoSoundChannelSetPan(cmd, &g_Channels[AKAO_SFX_SLOT_3]); }

void AkaoCmd_AF_SlidePanSlot3(AkaoCmd* cmd) { AkaoSoundChannelSlidePan(cmd, &g_Channels[AKAO_SFX_SLOT_3]); }

static void AkaoSoundChannelSetPitch(AkaoCmd* cmd, AkaoChannel* channels) {
    s32 pitch = (s8)cmd->params[0] << 8;

    channels[0].pitchMulSoundSlideSteps = channels[1].pitchMulSoundSlideSteps = 0;
    channels[0].pitchMulSound = channels[1].pitchMulSound = pitch;
    channels[0].voiceAttr.mask |= SPU_VOICE_PITCH;
    channels[1].voiceAttr.mask |= SPU_VOICE_PITCH;
}

static void AkaoSoundChannelSlidePitch(AkaoCmd* cmd, AkaoChannel* channels) {
    s32 temp;
    s32 steps;

    steps = 1;
    temp = cmd->params[0] != 0;
    if (temp) {
        steps = cmd->params[0];
    }
    channels[0].pitchMulSoundSlideStep = (s32)(((s8)cmd->params[1] << 8) - channels[0].pitchMulSound) / steps;
    temp = (s32)(((s8)cmd->params[1] << 8) - channels[1].pitchMulSound) / steps;
    channels[1].pitchMulSoundSlideStep = temp;
    channels[0].pitchMulSoundSlideSteps = channels[1].pitchMulSoundSlideSteps = steps;
}

void AkaoCmd_BC_SetAllPitch(AkaoCmd* cmd) {
    AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_BD_SlideAllPitch(AkaoCmd* cmd) {
    AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_3]);
    AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_2]);
    AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_1]);
    AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_0]);
}

void AkaoCmd_B0_SetPitchSlot2(AkaoCmd* cmd) { AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_2]); }

void AkaoCmd_B4_SlidePitchSlot2(AkaoCmd* cmd) { AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_2]); }

void AkaoCmd_B1_SetPitchSlot1(AkaoCmd* cmd) { AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_1]); }

void AkaoCmd_B5_SlidePitchSlot1(AkaoCmd* cmd) { AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_1]); }

void AkaoCmd_B2_SetPitchSlot0(AkaoCmd* cmd) { AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_0]); }

void AkaoCmd_B6_SlidePitchSlot0(AkaoCmd* cmd) { AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_0]); }

void AkaoCmd_B3_SetPitchSlot3(AkaoCmd* cmd) { AkaoSoundChannelSetPitch(cmd, &g_Channels[AKAO_SFX_SLOT_3]); }

void AkaoCmd_B7_SlidePitchSlot3(AkaoCmd* cmd) { AkaoSoundChannelSlidePitch(cmd, &g_Channels[AKAO_SFX_SLOT_3]); }

void AkaoCmd_D0_SetTempo(AkaoCmd* cmd) {
    s32 tempo = (s8)cmd->params[0];
    g_AkaoTempoMulMusicSlideSteps = 0;
    g_AkaoTempoMulMusic = tempo << 16;
}

void AkaoCmd_D1_TempoSlideFromCurr(AkaoCmd* cmd) {
    s32 steps;
    s32 effectiveSteps;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    g_AkaoTempoMulMusicSlideStep = (((s8)cmd->params[1] << 16) - g_AkaoTempoMulMusic) / effectiveSteps;
    g_AkaoTempoMulMusicSlideSteps = effectiveSteps;
}

// The steps are the second parameter here and in AkaoCmd_D6, the first one in the volume slides.
void AkaoCmd_D2_TempoSlideBetweenTargets(AkaoCmd* cmd) {
    s32 delta;
    s32 startVal;
    s32 steps;
    s32 effectiveSteps;

    steps = cmd->params[1];
    startVal = (s8)cmd->params[0] << 16;
    g_AkaoTempoMulMusic = startVal;
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    delta = ((s8)cmd->params[2] << 16) - startVal;
    g_AkaoTempoMulMusicSlideSteps = effectiveSteps;
    g_AkaoTempoMulMusicSlideStep = delta / effectiveSteps;
}

void AkaoCmd_D4_SetPitch(AkaoCmd* cmd) {
    s32 pitch = (s8)cmd->params[0];
    g_AkaoPitchMulMusicSlideSteps = 0;
    g_AkaoPitchMulMusic = pitch << 16;
}

void AkaoCmd_D5_PitchSlideFromCurr(AkaoCmd* cmd) {
    s32 steps;
    s32 effectiveSteps;
    s32 step;

    steps = cmd->params[0];
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    step = (((s8)cmd->params[1] << 16) - g_AkaoPitchMulMusic) / effectiveSteps;
    g_AkaoPitchMulMusicSlideSteps = effectiveSteps;
    g_AkaoPitchMulMusicSlideStep = step;
}

void AkaoCmd_D6_PitchSlideBetweenTargets(AkaoCmd* cmd) {
    s32 delta;
    s32 startVal;
    s32 steps;
    s32 effectiveSteps;

    steps = cmd->params[1];
    startVal = (s8)cmd->params[0] << 16;
    g_AkaoPitchMulMusic = startVal;
    effectiveSteps = 1;
    if (steps) {
        effectiveSteps = steps;
    }
    delta = ((s8)cmd->params[2] << 16) - startVal;
    g_AkaoPitchMulMusicSlideSteps = effectiveSteps;
    g_AkaoPitchMulMusicSlideStep = delta / effectiveSteps;
}

static void AkaoCmd_F0_StopMusic(void) { AkaoMusicStopChannels12(); }

// All but the menu ones.
static void AkaoCmd_F1_StopAllSounds(void) { AkaoSoundChannelsStop(); }

static void AkaoCmd_80_SetStereoMode(AkaoCmd* cmd) {
    g_AkaoBgmLanes[0].stereoMono = AKAO_STEREO;
    AkaoMusicVolUpdate();
    AkaoSoundVolUpdate();
}

void AkaoCmd_82_SetStereoChannels(AkaoCmd* cmd) {
    g_AkaoBgmLanes[0].stereoMono = AKAO_STEREO_CHANNELS;
    AkaoMusicVolUpdate();
    AkaoSoundVolUpdate();
}

static void AkaoCmd_81_SetMonoMode(AkaoCmd* cmd) {
    g_AkaoBgmLanes[0].stereoMono = AKAO_MONO;
    AkaoMusicVolUpdate();
    AkaoSoundVolUpdate();
}

void AkaoCmd_90_SetMuteMusicMask(AkaoCmd* cmd) {
    AkaoChannel* channel;
    u16 i;

    g_AkaoMuteMusicMask = cmd->params[0];
    for (i = 0, channel = g_Channels; i < AKAO_NUM_VOICES; i++, channel++) {
        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
    }
}

void AkaoCmd_92_SetCondition(AkaoCmd* cmd) { g_AkaoBgmLanes[0].condition = cmd->params[0]; }

// Silences the music voices and holds the music until AkaoCmd_9A.
void AkaoCmd_9B_PauseMusic(AkaoCmd* cmd) {
    s32 savedMask;
    s32 bit;
    s32 pendingBits;
    u16 voiceIdx;
    AkaoVoiceAttr* attr;

    if (g_AkaoBgmLanes->activeMask) {
        pendingBits = (g_AkaoBgmLanes->activeMask | g_AkaoBgmLanes->overMask | g_AkaoBgmLanes->altMask) &
                      ~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask);
        if (pendingBits) {
            attr = &g_AkaoVoiceAttr;
            attr->vol_l = attr->vol_r = 0;
            attr->sr = AKAO_SUSTAIN_RATE_MAX;

            for (bit = 1, voiceIdx = 0; pendingBits != 0; bit <<= 1, voiceIdx += 1) {
                if (pendingBits & bit) {
                    attr = &g_AkaoVoiceAttr;
                    attr->mask = AKAO_UPDATE_SPU_VOICE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR;
                    AkaoUpdateChannelParamsToSpu(voiceIdx, attr);
                    pendingBits ^= bit;
                }
            }
        }
        savedMask = g_AkaoBgmLanes->activeMask;
        g_AkaoBgmLanes->activeMask = 0;
        g_AkaoBgmLanes->activeMaskStored = savedMask;
    }
    g_AkaoControlFlags |= AKAO_CONTROL_PAUSE_MUSIC_UPDATE;
}

// Lets the held music go on.
void AkaoCmd_9A_ResumeMusic(void) {
    AkaoChannel* channel;
    s32 savedMask;
    s32 bit;
    s32 pendingBits;

    pendingBits = g_AkaoBgmLanes->activeMaskStored;
    if (pendingBits) {
        bit = 1;
        channel = g_Channels;
        do {
            if (pendingBits & bit) {
                pendingBits ^= bit;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR;
            }
            bit <<= 1;
            channel++;
        } while (pendingBits);
        savedMask = g_AkaoBgmLanes->activeMaskStored;
        g_AkaoBgmLanes->activeMaskStored = 0;
        g_AkaoBgmLanes->activeMask = savedMask;
        AkaoUpdateNoiseVoices();
        AkaoUpdateReverbVoices();
        AkaoUpdatePitchLfoVoices();
    }
    g_AkaoControlFlags &= ~AKAO_CONTROL_PAUSE_MUSIC_UPDATE;
}

// Silences and holds all sound effects but the menu ones.
void AkaoCmd_9D_PauseSfx(void) {
    s32 savedMask;
    s32 newMask;
    s32 bit;
    u16 voiceIdx;
    AkaoVoiceAttr* attr;

    newMask = g_AkaoSfxLanes->activeMask;
    savedMask = newMask;
    if (newMask) {
        if (g_Channels[AKAO_SFX_SLOT_3].playingType == AKAO_MENU) {
            newMask &= ~AKAO_VOICES_MENU;
        }
        //! @bug a second pause while a menu sound plays forgets the sounds held by the first
        g_AkaoSfxLanes->activeMaskStored = newMask;
        g_AkaoSfxLanes->activeMask = newMask ^ savedMask;

        attr = &g_AkaoVoiceAttr;
        attr->vol_l = attr->vol_r = 0;
        attr->sr = AKAO_SUSTAIN_RATE_MAX;

        for (bit = 1 << AKAO_FIRST_SFX_VOICE, voiceIdx = AKAO_FIRST_SFX_VOICE; newMask != 0; bit <<= 1, voiceIdx += 1) {
            if (newMask & bit) {
                attr = &g_AkaoVoiceAttr;
                attr->mask = AKAO_UPDATE_SPU_VOICE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR;
                AkaoUpdateChannelParamsToSpu(voiceIdx, attr);
                newMask ^= bit;
            }
        }
    }
    g_AkaoControlFlags |= AKAO_CONTROL_PAUSE_SFX;
}

// Lets the held sound effects go on.
void AkaoCmd_9C_ResumeSfx(void) {
    AkaoChannel* channel;
    s32 savedMask;
    s32 bit;
    s32 pendingBits;

    pendingBits = g_AkaoSfxLanes->activeMaskStored;
    if (pendingBits) {
        for (bit = 1 << AKAO_FIRST_SFX_VOICE, channel = &g_Channels[AKAO_SFX_SLOT_0]; pendingBits != 0;
             bit <<= 1, channel++) {
            if (pendingBits & bit) {
                pendingBits ^= bit;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE | SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR;
            }
        }
        savedMask = g_AkaoSfxLanes->activeMaskStored;
        g_AkaoSfxLanes->activeMaskStored = 0;
        g_AkaoSfxLanes->activeMask = savedMask; //! @bug drops a menu sound that still plays, its key stays on
        AkaoUpdateNoiseVoices();
        AkaoUpdateReverbVoices();
        AkaoUpdatePitchLfoVoices();
    }
    g_AkaoControlFlags &= ~AKAO_CONTROL_PAUSE_SFX;
}

static void AkaoCmd_E0_SetReverbPan(AkaoCmd* cmd) {
    g_AkaoReverbPan = cmd->params[0] & AKAO_PAN_MAX;
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_REVERB;
}

// Changes the reverb depth, and puts the reverb on all voices unless params[0] is 0.
static void AkaoCmd_E4_SetReverbMul(AkaoCmd* cmd) {
    u8 mul = cmd->params[0];

    g_AkaoReverbMul = mul;
    if (mul) {
        g_AkaoControlFlags |= AKAO_CONTROL_REVERB_ENABLE;
    } else {
        g_AkaoControlFlags &= ~AKAO_CONTROL_REVERB_ENABLE;
    }
    AkaoUpdateReverbVoices();
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_REVERB;
}

static void AkaoCmd_F2_ClearSavedMusic0(void) { g_AkaoPrevBgmLanes[0].musicId = BGM_NONE; }

static void AkaoCmd_F3_ClearSavedMusic1(void) { g_AkaoPrevBgmLanes[1].musicId = BGM_NONE; }

// Moves the sound effects to the second set of music channels and stops them. A menu sound is not kept.
//! @bug spoils the old song if a crossfade is still running there
void AkaoCmd_F4_SaveState(AkaoCmd* cmd) {
    u32* src;
    u32* dst;
    AkaoSoundConfig* savedLane;
    u16 i;

    AkaoSoundSyncKeyStatus();
    src = (u32*)&g_Channels[AKAO_SFX_SLOT_0];
    dst = (u32*)&g_Channels[AKAO_NUM_VOICES];
    i = sizeof(AkaoChannel) * AKAO_NUM_SFX_VOICES / sizeof(u32);
    do {
        i--;
        *dst++ = *src++;
    } while (i);
    i = sizeof(AkaoSoundConfig) / sizeof(u32);
    src = (u32*)g_AkaoSfxLanes;
    savedLane = (AkaoSoundConfig*)dst;
    do {
        i--;
        *dst++ = *src++;
    } while (i);
    if (g_Channels[AKAO_SFX_SLOT_3].playingType == AKAO_MENU) {
        savedLane->activeMask &= ~AKAO_VOICES_MENU;
        savedLane->onMask &= ~AKAO_VOICES_MENU;
    }
    g_AkaoControlFlags |= AKAO_CONTROL_STATE_SAVED;
    AkaoSoundChannelsStop();
    cmd->params[0] = AKAO_VOL_MAX;
    AkaoCmd_B8_SetAllVolBalance(cmd);
    cmd->params[0] = 0;
    AkaoCmd_BC_SetAllPitch(cmd);
}

// Goes on with the sound effects of AkaoCmd_F4, unless a song has used the channels since.
void AkaoCmd_F5_RestoreState(AkaoCmd* cmd) {
    u32* src;
    u32* dst;
    u32 active;
    u16 i;

    if (g_AkaoControlFlags & AKAO_CONTROL_STATE_SAVED) {
        src = (u32*)&g_Channels[AKAO_NUM_VOICES];
        dst = (u32*)&g_Channels[AKAO_SFX_SLOT_0];
        i = sizeof(AkaoChannel) * AKAO_NUM_SFX_VOICES / sizeof(u32);
        do {
            i--;
            *dst++ = *src++;
        } while (i);
        active = g_AkaoSfxLanes[0].activeMask;
        i = sizeof(AkaoSoundConfig) / sizeof(u32);
        dst = (u32*)g_AkaoSfxLanes;
        do {
            i--;
            *dst++ = *src++;
        } while (i);
        g_AkaoSfxLanes->offMask = active & ~g_AkaoSfxLanes->activeMask;
        g_AkaoControlFlags &= ~AKAO_CONTROL_STATE_SAVED;
        AkaoUpdateNoiseVoices();
        AkaoUpdateReverbVoices();
        AkaoUpdatePitchLfoVoices();
        g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
    }
}

// Plays the stream at params[0] with the pan params[1] and the volume params[2], without reverb.
static void AkaoCmd_F8_PlayStream(AkaoCmd* cmd) {
    AkaoStreamInit(cmd);
    g_AkaoSfxLanes->activeMask &= ~g_AkaoStreamMask;
    g_AkaoSfxLanes->reverbMask &= ~g_AkaoStreamMask;
    AkaoUpdateReverbVoices();
}

// Same with reverb.
static void AkaoCmd_F9_PlayStreamReverb(AkaoCmd* cmd) {
    AkaoStreamInit(cmd);
    g_AkaoSfxLanes->activeMask &= ~g_AkaoStreamMask;
    g_AkaoSfxLanes->reverbMask |= g_AkaoStreamMask;
    AkaoUpdateReverbVoices();
}

static void AkaoCmd_FA_StopStream(void) { AkaoStreamStop(); }

static void AkaoCmd_Null(AkaoCmd* cmd) {}

static void AkaoClearTransferCallback(void) { SpuSetTransferCallback(NULL); } // unused

static void AkaoStreamVoiceAttrMono(void);
static void AkaoStreamVoiceAttrSplit(void);
static void AkaoStreamTransferCallbackMono(void);
static void AkaoStreamTransferCallbackSplit(void);

void AkaoStreamInit(AkaoCmd* cmd) {
    u32 flags;
    u32 loopOffset;

    g_AkaoSfxLanes->offMask |= g_AkaoStreamMask;
    SpuSetTransferCallback(NULL);
    SpuSetIRQ(SPU_OFF);
    SpuSetIRQCallback(NULL);
    g_AkaoStreamSrc = (u8*)cmd->params[0];
    g_AkaoStreamPan = cmd->params[1];
    g_AkaoStreamVol = cmd->params[2] << 7;
    g_AkaoStreamRemainingBytes = *(u32*)g_AkaoStreamSrc;
    if (g_AkaoStreamRemainingBytes) {
        g_AkaoStreamSrc += 4;

        flags = *(u32*)g_AkaoStreamSrc;
        g_AkaoStreamFormat = flags;
        g_AkaoStreamSrc += 4;

        loopOffset = *(u32*)g_AkaoStreamSrc;
        g_AkaoStreamSrc += 8;
        if (flags & AKAO_STREAM_LOOP) {
            g_AkaoStreamLoopSrc = g_AkaoStreamSrc + loopOffset;
        } else {
            g_AkaoStreamLoopSrc = NULL;
        }
        if (flags & AKAO_STREAM_LOOP) {
            g_AkaoStreamLoopSize = g_AkaoStreamRemainingBytes - loopOffset;
        } else {
            g_AkaoStreamLoopSize = 0;
        }
        if (flags & AKAO_STREAM_STEREO) {
            AkaoStreamVoiceAttrSplit();
            SpuSetTransferCallback(AkaoStreamTransferCallbackSplit);
            g_AkaoStreamMask = 3 << AKAO_STREAM_VOICE;
        } else {
            AkaoStreamVoiceAttrMono();
            SpuSetTransferCallback(AkaoStreamTransferCallbackMono);
            g_AkaoStreamMask = 1 << AKAO_STREAM_VOICE;
        }
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        SpuSetTransferStartAddr(AKAO_SPU_STREAM);
        SpuWrite(g_AkaoStreamSrc, AKAO_STREAM_BLOCK * 2);
        if (g_AkaoStreamRemainingBytes > AKAO_STREAM_BLOCK * 2) {
            g_AkaoStreamRemainingBytes -= AKAO_STREAM_BLOCK * 2;
            g_AkaoStreamSrc += AKAO_STREAM_BLOCK * 2;
        } else {
            g_AkaoStreamRemainingBytes = 0;
        }
    }
    g_AkaoSfxLanes->pitchLfoMask &= ~g_AkaoStreamMask;
    g_AkaoSfxLanes->noiseMask &= ~g_AkaoStreamMask;
    AkaoUpdatePitchLfoVoices();
    AkaoUpdateNoiseVoices();
    AkaoSoundChannelsClear(0, 1);
}

static void AkaoStreamVoiceAttrMono(void) {
    AkaoVoiceAttr* attr;

    attr = &g_AkaoVoiceAttr;
    attr->mask = AKAO_UPDATE_SPU_ALL;
    attr->addr = AKAO_SPU_STREAM;
    attr->loop_addr = AKAO_SPU_STREAM;
    attr->vol_l = (g_AkaoStreamPan ^ AKAO_PAN_MAX) * g_AkaoStreamVol >> 7;
    attr->vol_r = g_AkaoStreamVol * g_AkaoStreamPan >> 7;
    attr->ar = 0;
    attr->dr = 0xF;
    attr->sl = 0xF;
    attr->sr = AKAO_SUSTAIN_RATE_MAX;
    attr->rr = 6;
    attr->a_mode = SPU_VOICE_LINEARIncN;
    attr->s_mode = SPU_VOICE_LINEARDecN;
    attr->r_mode = SPU_VOICE_LINEARDecN;
    attr->pitch = g_AkaoStreamFormat >> 16;
    AkaoUpdateChannelParamsToSpu(AKAO_STREAM_VOICE, attr);
}

// Stereo: the left voice plays the first half of every block, the right one the second. The pan is not used.
static void AkaoStreamVoiceAttrSplit(void) {
    AkaoVoiceAttr* attr;

    attr = &g_AkaoVoiceAttr;
    attr->mask = AKAO_UPDATE_SPU_ALL;
    attr->vol_l = g_AkaoStreamVol >> 1;
    attr->vol_r = 0;
    attr->addr = AKAO_SPU_STREAM;
    attr->loop_addr = (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK);
    attr->ar = 0;
    attr->dr = 0xF;
    attr->sl = 0xF;
    attr->sr = AKAO_SUSTAIN_RATE_MAX;
    attr->rr = 6;
    attr->a_mode = SPU_VOICE_LINEARIncN;
    attr->s_mode = SPU_VOICE_LINEARDecN;
    attr->r_mode = SPU_VOICE_LINEARDecN;
    attr->pitch = g_AkaoStreamFormat >> 16;
    AkaoUpdateChannelParamsToSpu(AKAO_STREAM_VOICE, attr);

    attr->mask = AKAO_UPDATE_SPU_ALL;
    attr->vol_l = 0;
    attr->vol_r = g_AkaoStreamVol >> 1;
    attr->addr = (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK / 2);
    attr->loop_addr = (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK * 3 / 2);
    AkaoUpdateChannelParamsToSpu(AKAO_STREAM_VOICE + 1, attr);
}

static void AkaoStreamIrqCallbackMono0(void);

// The first two blocks are in SPU memory: starts playing, and refilling if there is more.
static void AkaoStreamTransferCallbackMono(void) {
    SpuSetTransferCallback(NULL);
    if (g_AkaoStreamRemainingBytes) {
        SpuSetIRQ(SPU_OFF);
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackMono0);
        SpuSetIRQ(SPU_ON);
    }
    SpuSetKey(SPU_ON, g_AkaoStreamMask);
    g_AkaoSfxLanes->offMask &= ~g_AkaoStreamMask;
}

static void AkaoStreamIrqCallbackSplit0(void);

static void AkaoStreamTransferCallbackSplit(void) {
    SpuSetTransferCallback(NULL);
    if (g_AkaoStreamRemainingBytes) {
        SpuSetIRQ(SPU_OFF);
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackSplit0);
        SpuSetIRQ(SPU_ON);
    }
    SpuSetKey(SPU_ON, g_AkaoStreamMask);
    g_AkaoSfxLanes->offMask &= ~g_AkaoStreamMask;
}

static void AkaoStreamIrqCallbackMono1(void);

// The second block starts to play: refills the first one. Mono1 does it the other way round.
//! @bug at the end the stream stops as soon as the last block starts to play, so that one is not heard
static void AkaoStreamIrqCallbackMono0(void) {
    if (g_AkaoStreamRemainingBytes == 0) {
        return;
    }
    SpuSetTransferStartAddr(AKAO_SPU_STREAM);
    SpuWrite(g_AkaoStreamSrc, AKAO_STREAM_BLOCK);
    SpuSetIRQ(SPU_OFF);
    if (g_AkaoStreamRemainingBytes > AKAO_STREAM_BLOCK) {
        SpuSetIRQAddr(AKAO_SPU_STREAM);
        SpuSetIRQCallback(AkaoStreamIrqCallbackMono1);
        SpuSetIRQ(SPU_ON);
        g_AkaoStreamRemainingBytes -= AKAO_STREAM_BLOCK;
        g_AkaoStreamSrc += AKAO_STREAM_BLOCK;
        return;
    }
    if (g_AkaoStreamLoopSrc) {
        SpuSetIRQAddr(AKAO_SPU_STREAM);
        SpuSetIRQCallback(AkaoStreamIrqCallbackMono1);
        SpuSetIRQ(SPU_ON);
        g_AkaoStreamSrc = g_AkaoStreamLoopSrc;
        g_AkaoStreamRemainingBytes = g_AkaoStreamLoopSize;
        return;
    }
    g_AkaoStreamRemainingBytes = 0;
    SpuSetIRQAddr(AKAO_SPU_STREAM);
    SpuSetIRQCallback(AkaoStreamStop);
    SpuSetIRQ(SPU_ON);
}

static void AkaoStreamIrqCallbackMono1(void) {
    if (g_AkaoStreamRemainingBytes == 0) {
        return;
    }
    SpuSetTransferStartAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
    SpuWrite(g_AkaoStreamSrc, AKAO_STREAM_BLOCK);
    SpuSetIRQ(SPU_OFF);
    if (g_AkaoStreamRemainingBytes > AKAO_STREAM_BLOCK) {
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackMono0);
        SpuSetIRQ(SPU_ON);
        g_AkaoStreamRemainingBytes -= AKAO_STREAM_BLOCK;
        g_AkaoStreamSrc += AKAO_STREAM_BLOCK;
        return;
    }
    if (g_AkaoStreamLoopSrc) {
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackMono0);
        SpuSetIRQ(SPU_ON);
        g_AkaoStreamSrc = g_AkaoStreamLoopSrc;
        g_AkaoStreamRemainingBytes = g_AkaoStreamLoopSize;
        return;
    }
    g_AkaoStreamRemainingBytes = 0;
    SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
    SpuSetIRQCallback(AkaoStreamStop);
    SpuSetIRQ(SPU_ON);
}

static void AkaoStreamIrqCallbackSplit1(void);

// Same as Mono0 and Mono1, bug included, for two voices.
static void AkaoStreamIrqCallbackSplit0(void) {
    if (g_AkaoStreamRemainingBytes == 0) {
        return;
    }
    SpuSetTransferStartAddr(AKAO_SPU_STREAM);
    SpuWrite(g_AkaoStreamSrc, AKAO_STREAM_BLOCK);
    SpuSetIRQ(SPU_OFF);
    SpuSetVoiceLoopStartAddr(AKAO_STREAM_VOICE, AKAO_SPU_STREAM);
    SpuSetVoiceLoopStartAddr(AKAO_STREAM_VOICE + 1, (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK / 2));
    if (g_AkaoStreamRemainingBytes > AKAO_STREAM_BLOCK) {
        SpuSetIRQAddr(AKAO_SPU_STREAM);
        SpuSetIRQCallback(AkaoStreamIrqCallbackSplit1);
        g_AkaoStreamRemainingBytes -= AKAO_STREAM_BLOCK;
        g_AkaoStreamSrc += AKAO_STREAM_BLOCK;
    } else if (g_AkaoStreamLoopSrc) {
        SpuSetIRQAddr(AKAO_SPU_STREAM);
        SpuSetIRQCallback(AkaoStreamIrqCallbackSplit1);
        g_AkaoStreamSrc = g_AkaoStreamLoopSrc;
        g_AkaoStreamRemainingBytes = g_AkaoStreamLoopSize;
    } else {
        g_AkaoStreamRemainingBytes = 0;
        SpuSetIRQAddr(AKAO_SPU_STREAM);
        SpuSetIRQCallback(AkaoStreamStop);
    }
    SpuSetIRQ(SPU_ON);
}

static void AkaoStreamIrqCallbackSplit1(void) {
    if (g_AkaoStreamRemainingBytes == 0) {
        return;
    }
    SpuSetTransferStartAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
    SpuWrite(g_AkaoStreamSrc, AKAO_STREAM_BLOCK);
    SpuSetIRQ(SPU_OFF);
    SpuSetVoiceLoopStartAddr(AKAO_STREAM_VOICE, (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
    SpuSetVoiceLoopStartAddr(AKAO_STREAM_VOICE + 1, (AKAO_SPU_STREAM + AKAO_STREAM_BLOCK * 3 / 2));
    if (g_AkaoStreamRemainingBytes > AKAO_STREAM_BLOCK) {
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackSplit0);
        g_AkaoStreamRemainingBytes -= AKAO_STREAM_BLOCK;
        g_AkaoStreamSrc += AKAO_STREAM_BLOCK;
    } else if (g_AkaoStreamLoopSrc) {
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamIrqCallbackSplit0);
        g_AkaoStreamSrc = g_AkaoStreamLoopSrc;
        g_AkaoStreamRemainingBytes = g_AkaoStreamLoopSize;
    } else {
        g_AkaoStreamRemainingBytes = 0;
        SpuSetIRQAddr((AKAO_SPU_STREAM + AKAO_STREAM_BLOCK));
        SpuSetIRQCallback(AkaoStreamStop);
    }
    SpuSetIRQ(SPU_ON);
}

static void AkaoRunQueue(void) {
    AkaoCmd* cmd;

    for (cmd = g_AkaoCommandQueue; g_AkaoCommandQueueCount; g_AkaoCommandQueueCount--, cmd++) {
        g_AkaoCommandHandler[(u8)cmd->opcode](cmd);
    }
}

// Takes the next free entry of the queue. The original does not check its size: there the sequencer runs four times in
// every frame, but the port can draw frames faster than that.
static void AkaoGetCommandQueue(AkaoCmd** outCmd) {
    if (g_AkaoCommandQueueCount >= LEN(g_AkaoCommandQueue)) {
        AkaoRunQueue();
    }
    *outCmd = &g_AkaoCommandQueue[g_AkaoCommandQueueCount];
    g_AkaoCommandQueueCount++;
}

// Queues the command in g_AkaoCmd for the next sequencer update. Returns 1 for a song that already plays and -1 for
// music data without the AKAO signature; neither is queued.
s32 AkaoExec(void) {
    AkaoCmd* command;
    u8* data;
    u16 musicId;
    u16 dataSize;
    u16 reverbMode;
    s32 result;

    result = 0;
    EnterCriticalSection(); // the sequencer runs in another thread
    g_AkaoMutex = 1;

    switch (g_AkaoCmd.opcode) {
    case AKAO_PLAY_MUSIC:
    case AKAO_PLAY_MUSIC_SAVE_CURR:
    case AKAO_PLAY_MUSIC_SWAP_SAVED:
    case AKAO_FADE_PLAY_MUSIC:
    case AKAO_FADE_PLAY_MUSIC_SAVE_CURR:
        data = (u8*)g_AkaoCmd.params[0];
        if (data[0] == 'A' && data[1] == 'K' && data[2] == 'A' && data[3] == 'O') {
            data += 4;
            musicId = *(u16*)data;
            data += 2;
            dataSize = *(u16*)data;
            data += 2;
            reverbMode = *(u16*)data;
            data += 8;
            if (g_AkaoBgmLanes[0].musicId != musicId) {
                SetReverbMode(reverbMode);
                AkaoGetCommandQueue(&command);
                command->params[0] = (uintptr_t)data;
                command->params[1] = dataSize;
                command->params[2] = musicId;
                command->params[3] = g_AkaoCmd.params[1];
                command->opcode = g_AkaoCmd.opcode;
            } else {
                result = 1;
            }
        } else {
            result = -1;
        }
        break;
    case AKAO_PLAY_ONE_CONSECUTIVE_SOUND:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->opcode = AKAO_PLAY_SOUND;
        break;
    case AKAO_PLAY_TWO_CONSECUTIVE_SOUNDS:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[1] + 1;
        command->opcode = AKAO_PLAY_TWO_SOUNDS;
        break;
    case AKAO_PLAY_THREE_CONSECUTIVE_SOUNDS:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[1] + 1;
        command->params[3] = g_AkaoCmd.params[1] + 2;
        command->opcode = AKAO_PLAY_THREE_SOUNDS;
        break;
    case AKAO_PLAY_FOUR_CONSECUTIVE_SOUNDS:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[1] + 1;
        command->params[3] = g_AkaoCmd.params[1] + 2;
        command->params[4] = g_AkaoCmd.params[1] + 3;
        command->opcode = AKAO_PLAY_FOUR_SOUNDS;
        break;
    case AKAO_SET_TEMPO_AND_PITCH:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->opcode = AKAO_SET_TEMPO;
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->opcode = AKAO_SET_PITCH;
        break;
    case AKAO_TEMPO_AND_PITCH_SLIDE_FROM_CURR:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->opcode = AKAO_TEMPO_SLIDE_FROM_CURR;
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->opcode = AKAO_PITCH_SLIDE_FROM_CURR;
        break;
    case AKAO_TEMPO_AND_PITCH_SLIDE_BETWEEN_TARGETS:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[2];
        command->opcode = AKAO_TEMPO_SLIDE_BETWEEN_TARGETS;
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[2];
        command->opcode = AKAO_PITCH_SLIDE_BETWEEN_TARGETS;
        break;
    case AKAO_PAUSE_ALL:
        AkaoGetCommandQueue(&command);
        command->opcode = AKAO_PAUSE_MUSIC;
        AkaoGetCommandQueue(&command);
        command->opcode = AKAO_PAUSE_SFX;
        break;
    case AKAO_RESUME_ALL:
        AkaoGetCommandQueue(&command);
        command->opcode = AKAO_RESUME_MUSIC;
        AkaoGetCommandQueue(&command);
        command->opcode = AKAO_RESUME_SFX;
        break;
    default:
        AkaoGetCommandQueue(&command);
        command->params[0] = g_AkaoCmd.params[0];
        command->params[1] = g_AkaoCmd.params[1];
        command->params[2] = g_AkaoCmd.params[2];
        command->params[3] = g_AkaoCmd.params[3];
        command->params[4] = g_AkaoCmd.params[4];
        command->opcode = g_AkaoCmd.opcode;
        break;
    }

    g_AkaoMutex = 0;
    ExitCriticalSection();
    // On the PlayStation the timer ran the queue within 4 ms. Here it only does so when the game waits, and by then a
    // field has loaded its models over the song.
    AkaoExecuteCommandsQueue();
    return result;
}

// Runs a command at once instead of queuing it. The ones that play music are ignored.
s32 AkaoDispatchCommand(AkaoCmd* cmd) {
    switch (cmd->opcode) {
    case AKAO_PLAY_MUSIC:
    case AKAO_PLAY_MUSIC_SAVE_CURR:
    case AKAO_PLAY_MUSIC_SWAP_SAVED:
    case AKAO_FADE_PLAY_MUSIC:
    case AKAO_FADE_PLAY_MUSIC_SAVE_CURR:
        cmd->opcode = 0;
        break;
    case AKAO_PLAY_ONE_CONSECUTIVE_SOUND:
        cmd->opcode = AKAO_PLAY_SOUND;
        break;
    case AKAO_PLAY_TWO_CONSECUTIVE_SOUNDS:
        cmd->opcode = AKAO_PLAY_TWO_SOUNDS;
        cmd->params[2] = cmd->params[1] + 1;
        break;
    case AKAO_PLAY_THREE_CONSECUTIVE_SOUNDS:
        cmd->opcode = AKAO_PLAY_THREE_SOUNDS;
        cmd->params[2] = cmd->params[1] + 1;
        cmd->params[3] = cmd->params[1] + 2;
        break;
    case AKAO_PLAY_FOUR_CONSECUTIVE_SOUNDS:
        cmd->opcode = AKAO_PLAY_FOUR_SOUNDS;
        cmd->params[2] = cmd->params[1] + 1;
        cmd->params[3] = cmd->params[1] + 2;
        cmd->params[4] = cmd->params[1] + 3;
        break;
    case AKAO_SET_TEMPO_AND_PITCH:
        g_AkaoCommandHandler[AKAO_SET_TEMPO](cmd);
        cmd->opcode = AKAO_SET_PITCH;
        break;
    case AKAO_TEMPO_AND_PITCH_SLIDE_FROM_CURR:
        g_AkaoCommandHandler[AKAO_TEMPO_SLIDE_FROM_CURR](cmd);
        cmd->opcode = AKAO_PITCH_SLIDE_FROM_CURR;
        break;
    case AKAO_TEMPO_AND_PITCH_SLIDE_BETWEEN_TARGETS:
        g_AkaoCommandHandler[AKAO_TEMPO_SLIDE_BETWEEN_TARGETS](cmd);
        cmd->opcode = AKAO_PITCH_SLIDE_BETWEEN_TARGETS;
        break;
    case AKAO_PAUSE_ALL:
        g_AkaoCommandHandler[AKAO_PAUSE_MUSIC](cmd);
        cmd->opcode = AKAO_PAUSE_SFX;
        break;
    case AKAO_RESUME_ALL:
        g_AkaoCommandHandler[AKAO_RESUME_MUSIC](cmd);
        cmd->opcode = AKAO_RESUME_SFX;
        break;
    }
    g_AkaoCommandHandler[(u8)cmd->opcode](cmd);
    return 0;
}

static void AkaoExecuteCommandsQueue(void) {
    if (g_AkaoMutex == 0) {
        AkaoRunQueue();
    }
}

// Only the voice parameters marked dirty since the last update are sent to the SPU.
void AkaoUpdateChannelParamsToSpu(s32 voiceIdx, AkaoVoiceAttr* attr) {
    if (attr->mask & SPU_VOICE_PITCH) {
        SpuSetVoicePitch(voiceIdx, attr->pitch);
        attr->mask &= ~SPU_VOICE_PITCH;
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & AKAO_UPDATE_SPU_VOICE) {
        SpuSetVoiceVolume(voiceIdx, attr->vol_l, attr->vol_r);
        attr->mask &= ~AKAO_UPDATE_SPU_VOICE;
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & SPU_VOICE_WDSA) {
        SpuSetVoiceStartAddr(voiceIdx, attr->addr);
        attr->mask &= ~SPU_VOICE_WDSA;
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & SPU_VOICE_LSAX) {
        SpuSetVoiceLoopStartAddr(voiceIdx, attr->loop_addr);
        attr->mask &= ~SPU_VOICE_LSAX;
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & (SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR)) {
        SpuSetVoiceSRAttr(voiceIdx, attr->sr, attr->s_mode);
        attr->mask &= ~(SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR);
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & (SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_AR)) {
        SpuSetVoiceARAttr(voiceIdx, attr->ar, attr->a_mode);
        attr->mask &= ~(SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_AR);
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & (SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_RR)) {
        SpuSetVoiceRRAttr(voiceIdx, attr->rr, attr->r_mode);
        attr->mask &= ~(SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_RR);
        if (attr->mask == 0) {
            return;
        }
    }
    if (attr->mask & (SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SL)) {
        SpuSetVoiceDR(voiceIdx, attr->dr);
        SpuSetVoiceSL(voiceIdx, attr->sl);
        attr->mask &= ~(SPU_VOICE_ADSR_DR | SPU_VOICE_ADSR_SL);
    }
}

static void AkaoUpdateCdVolume(void) {
    g_SpuCommonAttr.mask = SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR | SPU_COMMON_CDREV;
    g_SpuCommonAttr.cd.reverb = 0;
    g_SpuCommonAttr.cd.volume.right = g_AkaoCdVol.i.hi;
    g_SpuCommonAttr.cd.volume.left = g_AkaoCdVol.i.hi;
    SpuSetCommonAttr(&g_SpuCommonAttr);
}

void AkaoMusicUpdateSlideAndDelay(AkaoChannel* channel, AkaoChannelConfig* config, u32 mask) {
    s32 vol, slide, level;
    u32 depth, base;
    s16* wave;

    if (channel->volSlideSteps != 0) {
        channel->volSlideSteps--;
        vol = channel->volumeLevel + channel->volSlideStep;

        if ((vol & 0xFFE00000) != (channel->volumeLevel & 0xFFE00000)) {
            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
        }

        channel->volumeLevel = vol;
    }

    if (channel->volBalanceSlideSteps) {
        channel->volBalanceSlideSteps--;
        vol = channel->volBalance + channel->volBalanceSlideStep;
        if (channel->updateFlags & AKAO_UPDATE_OVERLAY) {
            if ((vol & 0xFF00) != (channel->volBalance & 0xFF00)) {
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
        channel->volBalance = vol;
    }
    if (channel->volPanSlideSteps) {
        channel->volPanSlideSteps--;
        vol = channel->volPan + channel->volPanSlideStep;
        if ((vol & 0xFF00) != (channel->volPan & 0xFF00)) {
            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
        }
        channel->volPan = vol;
    }
    if (channel->vibratoDelayCur) {
        channel->vibratoDelayCur--;
    }
    if (channel->tremoloDelayCur) {
        channel->tremoloDelayCur--;
    }

    if (channel->noiseSwitchDelay != 0 && --channel->noiseSwitchDelay == 0) {
        config->noiseMask ^= mask;
        g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
        AkaoUpdateNoiseVoices();
    }

    if (channel->pitchLfoSwitchDelay != 0 && --channel->pitchLfoSwitchDelay == 0) {
        config->pitchLfoMask ^= mask;
        AkaoUpdatePitchLfoVoices();
    }

    if (channel->vibratoDepthSlideSteps != 0) {
        channel->vibratoDepthSlideSteps--;
        channel->vibratoDepth += channel->vibratoDepthSlideStep;

        depth = (channel->vibratoDepth & 0x7F00) >> 8;
        if (channel->vibratoDepth & 0x8000) {
            base = (depth * channel->basePitch) >> 7;
        } else {
            base = (depth * ((channel->basePitch * 15) >> 8)) >> 7;
        }

        channel->vibratoBase = base;

        if (!channel->vibratoDelayCur && channel->vibratoRateCur != 1) {
            wave = channel->vibratoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }

            vol = (channel->vibratoBase * wave[0]) >> 16;
            //! @bug vibratoPitch holds twice the value if it is positive: a match is by chance and loses an update
            if (vol != channel->vibratoPitch) {
                channel->vibratoPitch = vol;
                channel->voiceAttr.mask |= SPU_VOICE_PITCH;

                if (vol >= 0) {
                    channel->vibratoPitch = vol * 2;
                }
            }
        }
    }

    if (channel->tremoloDepthSlideSteps != 0) {
        channel->tremoloDepthSlideSteps--;
        channel->tremoloDepth += channel->tremoloDepthSlideStep;

        if (!channel->tremoloDelayCur && channel->tremoloRateCur != 1) {
            wave = channel->tremoloWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }

            level = ((channel->volumeLevel >> 16) * channel->volumeMultiplier) >> 7;
            vol = ((level * (channel->tremoloDepth >> 8)) << 9) >> 16;
            vol = (vol * wave[0]) >> 15;
            if (vol != channel->tremoloVol) {
                channel->tremoloVol = vol;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }

    if (channel->panLfoDepthSlideSteps != 0) {
        channel->panLfoDepthSlideSteps--;
        channel->panLfoDepth += channel->panLfoDepthSlideStep;

        if (channel->panLfoRateCur != 1) {
            wave = channel->panLfoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += channel->panLfoWave[2];
            }

            vol = ((channel->panLfoDepth >> 8) * wave[0]) >> 15;
            if (vol != channel->panLfoVol) {
                channel->panLfoVol = vol;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }

    if (channel->pitchSlideStepsCur != 0) {
        channel->pitchSlideStepsCur--;
        slide = channel->pitchSlide + channel->pitchSlideStep;

        if ((slide & 0xFFFF0000) != (channel->pitchSlide & 0xFFFF0000)) {
            channel->voiceAttr.mask |= SPU_VOICE_PITCH;
        }

        channel->pitchSlide = slide;
    }
}

void AkaoSoundUpdateSlideAndDelay(AkaoChannel* channel, u32 mask) {
    s32 vol, slide, level;
    u32 depth, base;
    s16* wave;

    if (channel->volSlideSteps != 0) {
        channel->volSlideSteps--;
        vol = channel->volumeLevel + channel->volSlideStep;

        if ((vol & 0xFFE00000) != (channel->volumeLevel & 0xFFE00000)) {
            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
        }

        channel->volumeLevel = vol;
    }

    if (channel->noiseSwitchDelay != 0 && --channel->noiseSwitchDelay == 0) {
        g_AkaoSfxLanes->noiseMask ^= mask;
        g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
        AkaoUpdateNoiseVoices();
    }

    if (channel->pitchLfoSwitchDelay != 0 && --channel->pitchLfoSwitchDelay == 0) {
        g_AkaoSfxLanes->pitchLfoMask ^= mask;
        AkaoUpdatePitchLfoVoices();
    }

    if (channel->vibratoDepthSlideSteps != 0) {
        channel->vibratoDepthSlideSteps--;
        channel->vibratoDepth += channel->vibratoDepthSlideStep;

        depth = (channel->vibratoDepth & 0x7F00) >> 8;
        if (channel->vibratoDepth & 0x8000) {
            base = (depth * channel->basePitch) >> 7;
        } else {
            base = (depth * ((channel->basePitch * 15) >> 8)) >> 7;
        }

        channel->vibratoBase = base;

        if (channel->vibratoRateCur != 1) {
            wave = channel->vibratoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }

            vol = (channel->vibratoBase * wave[0]) >> 16;
            //! @bug vibratoPitch holds twice the value if it is positive: a match is by chance and loses an update
            if (vol != channel->vibratoPitch) {
                channel->vibratoPitch = vol;
                channel->voiceAttr.mask |= SPU_VOICE_PITCH;

                if (vol >= 0) {
                    channel->vibratoPitch = vol * 2;
                }
            }
        }
    }

    if (channel->tremoloDepthSlideSteps != 0) {
        channel->tremoloDepthSlideSteps--;
        channel->tremoloDepth += channel->tremoloDepthSlideStep;

        if (channel->tremoloRateCur != 1) {
            wave = channel->tremoloWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += wave[2];
            }

            level = ((channel->volumeLevel >> 16) * channel->volumeMultiplier) >> 7;
            vol = ((level * (channel->tremoloDepth >> 8)) << 9) >> 16;
            vol = (vol * wave[0]) >> 15;
            if (vol != channel->tremoloVol) {
                channel->tremoloVol = vol;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }

    if (channel->panLfoDepthSlideSteps != 0) {
        channel->panLfoDepthSlideSteps--;
        channel->panLfoDepth += channel->panLfoDepthSlideStep;

        if (channel->panLfoRateCur != 1) {
            wave = channel->panLfoWave;
            if (wave[0] == 0 && wave[1] == 0) {
                wave += channel->panLfoWave[2];
            }

            vol = ((channel->panLfoDepth >> 8) * wave[0]) >> 15;
            if (vol != channel->panLfoVol) {
                channel->panLfoVol = vol;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }

    if (channel->pitchSlideStepsCur != 0) {
        channel->pitchSlideStepsCur--;
        slide = channel->pitchSlide + channel->pitchSlideStep;

        if ((slide & 0xFFFF0000) != (channel->pitchSlide & 0xFFFF0000)) {
            channel->voiceAttr.mask |= SPU_VOICE_PITCH;
        }

        channel->pitchSlide = slide;
    }
}

void AkaoMusicUpdatePitchAndVol(AkaoChannel* channel, u32 mask, u16 voice) {
    s32 baseVolume;
    s32 modulation;

    s32 sample;
    s32 rightVolume;

    baseVolume = ((channel->volumeLevel >> 16) * channel->volumeMultiplier) >> 7;
    if ((channel->updateFlags & AKAO_UPDATE_VIBRATO) && !channel->vibratoDelayCur) {
        if (!--channel->vibratoRateCur) {
            channel->vibratoRateCur = channel->vibratoRate;
            if (!channel->vibratoWave[0] && !channel->vibratoWave[1]) {
                channel->vibratoWave += channel->vibratoWave[2];
            }
            sample = *channel->vibratoWave++;
            modulation = (channel->vibratoBase * sample) >> 16;
            //! @bug vibratoPitch holds twice the value if it is positive: a match is by chance and loses an update
            if (modulation != channel->vibratoPitch) {
                channel->vibratoPitch = modulation;
                channel->voiceAttr.mask |= SPU_VOICE_PITCH;
                if (modulation >= 0) {
                    channel->vibratoPitch = modulation * 2;
                }
            }
        }
    }
    if ((channel->updateFlags & AKAO_UPDATE_TREMOLO) && !channel->tremoloDelayCur) {
        if (!--channel->tremoloRateCur) {
            channel->tremoloRateCur = channel->tremoloRate;
            if (!channel->tremoloWave[0] && !channel->tremoloWave[1]) {
                channel->tremoloWave += channel->tremoloWave[2];
            }
            modulation = ((baseVolume * (channel->tremoloDepth >> 8)) << 9) >> 16;
            sample = *channel->tremoloWave++;
            modulation = (modulation * sample) >> 15;
            if (modulation != channel->tremoloVol) {
                channel->tremoloVol = modulation;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_PAN_LFO) {
        if (!--channel->panLfoRateCur) {
            channel->panLfoRateCur = channel->panLfoRate;
            if (!channel->panLfoWave[0] && !channel->panLfoWave[1]) {
                channel->panLfoWave += channel->panLfoWave[2];
            }
            sample = *channel->panLfoWave++;
            modulation = ((channel->panLfoDepth >> 8) * sample) >> 15;
            if (modulation != channel->panLfoVol) {
                channel->panLfoVol = modulation;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_SIDE_CHAIN_VOL) {
        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
        baseVolume = ((s16)(channel[-1].voiceAttr.pitch * 2) * channel->volumeMultiplier) >> 7;
    }
    if (channel->voiceAttr.mask & AKAO_UPDATE_SPU_VOICE) {
        baseVolume += channel->tremoloVol;
        baseVolume = (baseVolume * (FIXED_HI(g_AkaoVolMulMusic) & AKAO_VOL_MAX)) >> 7;
        if (g_AkaoCrossfade[0].steps) {
            baseVolume = (baseVolume * (g_AkaoCrossfade[voice].volume >> 16)) >> 7;
        }
        modulation = ((channel->volPan >> 8) + channel->panLfoVol) & 0xFF;
        switch (g_AkaoBgmLanes[0].stereoMono) {
        case AKAO_STEREO:
            channel->voiceAttr.vol_l = (baseVolume * g_AkaoLeftVolumeTable[modulation]) >> 15;
            channel->voiceAttr.vol_r = (baseVolume * g_AkaoRightVolumeTable[modulation]) >> 15;
            break;
        case AKAO_STEREO_CHANNELS:
            channel->voiceAttr.vol_l = (baseVolume * g_AkaoLeftVolumeTable[modulation]) >> 15;
            rightVolume = (baseVolume * g_AkaoRightVolumeTable[modulation]) >> 15;
            channel->voiceAttr.vol_r = rightVolume;
            if (mask & AKAO_VOICES_ODD) {
                channel->voiceAttr.vol_r = ~rightVolume;
            } else {
                channel->voiceAttr.vol_l = ~channel->voiceAttr.vol_l;
            }
            break;
        default:
            channel->voiceAttr.vol_l = channel->voiceAttr.vol_r =
                (baseVolume * g_AkaoLeftVolumeTable[AKAO_PAN_CENTER]) >> 15;
            break;
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_SIDE_CHAIN_PITCH) {
        sample = channel[-1].voiceAttr.pitch + channel->vibratoPitch + (channel->pitchSlide >> 16);
        modulation = FIXED_U8(g_AkaoPitchMulMusic);
        if (modulation) {
            if (modulation < 0x80) {
                sample += (sample * modulation) >> 7;
            } else {
                sample = (sample * modulation) >> 8;
            }
        }
        channel->voiceAttr.pitch = sample & 0x3FFF;
        channel->voiceAttr.mask |= SPU_VOICE_PITCH;
    } else if (channel->voiceAttr.mask & SPU_VOICE_PITCH) {
        sample = channel->vibratoPitch + channel->basePitch + (channel->pitchSlide >> 16);
        modulation = FIXED_U8(g_AkaoPitchMulMusic);
        if (modulation) {
            if (modulation < 0x80) {
                sample += (sample * modulation) >> 7;
            } else {
                sample = (sample * modulation) >> 8;
            }
        }
        channel->voiceAttr.pitch = sample & 0x3FFF;
    }
}

void AkaoSoundUpdatePitchAndVol(AkaoChannel* channel, u32 mask) {
    s32 baseVolume;
    s32 modulation;
    s32 pan;
    s32 sample;
    s32 rightVolume;

    baseVolume = ((channel->volumeLevel >> 16) * channel->volumeMultiplier) >> 7;
    if (channel->updateFlags & AKAO_UPDATE_VIBRATO) {
        if (!--channel->vibratoRateCur) {
            channel->vibratoRateCur = channel->vibratoRate;
            if (!channel->vibratoWave[0] && !channel->vibratoWave[1]) {
                channel->vibratoWave += channel->vibratoWave[2];
            }
            sample = *channel->vibratoWave++;
            modulation = (channel->vibratoBase * sample) >> 16;
            //! @bug vibratoPitch holds twice the value if it is positive: a match is by chance and loses an update
            if (modulation != channel->vibratoPitch) {
                channel->vibratoPitch = modulation;
                channel->voiceAttr.mask |= SPU_VOICE_PITCH;
                if (modulation >= 0) {
                    channel->vibratoPitch = modulation * 2;
                }
            }
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_TREMOLO) {
        if (!--channel->tremoloRateCur) {
            channel->tremoloRateCur = channel->tremoloRate;
            if (!channel->tremoloWave[0] && !channel->tremoloWave[1]) {
                channel->tremoloWave += channel->tremoloWave[2];
            }
            modulation = ((baseVolume * (channel->tremoloDepth >> 8)) << 9) >> 16;
            sample = *channel->tremoloWave++;
            modulation = (modulation * sample) >> 15;
            if (modulation != channel->tremoloVol) {
                channel->tremoloVol = modulation;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_PAN_LFO) {
        if (!--channel->panLfoRateCur) {
            channel->panLfoRateCur = channel->panLfoRate;
            if (!channel->panLfoWave[0] && !channel->panLfoWave[1]) {
                channel->panLfoWave += channel->panLfoWave[2];
            }
            sample = *channel->panLfoWave++;
            modulation = ((channel->panLfoDepth >> 8) * sample) >> 15;
            if (modulation != channel->panLfoVol) {
                channel->panLfoVol = modulation;
                channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
            }
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_SIDE_CHAIN_VOL) {
        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
        baseVolume = ((s16)(channel[-1].voiceAttr.pitch * 2) * channel->volumeMultiplier) >> 7;
    }
    if (channel->voiceAttr.mask & AKAO_UPDATE_SPU_VOICE) {
        baseVolume = baseVolume + channel->tremoloVol;
        pan = AKAO_PAN_CENTER;
        if (channel->playingType != AKAO_MENU) {
            pan = ((channel->volPan >> 8) + channel->panLfoVol) & 0xFF;
            baseVolume = (baseVolume * (channel->volBalance >> 8)) >> 7;
        }
        switch (g_AkaoBgmLanes[0].stereoMono) {
        case AKAO_STEREO:
            channel->voiceAttr.vol_l = (baseVolume * g_AkaoLeftVolumeTable[pan]) >> 15;
            channel->voiceAttr.vol_r = (baseVolume * g_AkaoRightVolumeTable[pan]) >> 15;
            break;
        case AKAO_STEREO_CHANNELS:
            channel->voiceAttr.vol_l = (baseVolume * g_AkaoLeftVolumeTable[pan]) >> 15;
            rightVolume = (baseVolume * g_AkaoRightVolumeTable[pan]) >> 15;
            channel->voiceAttr.vol_r = rightVolume;
            if (mask & AKAO_VOICES_ODD) {
                channel->voiceAttr.vol_r = ~rightVolume;
            } else {
                channel->voiceAttr.vol_l = ~channel->voiceAttr.vol_l;
            }
            break;
        default:
            channel->voiceAttr.vol_l = channel->voiceAttr.vol_r =
                (baseVolume * g_AkaoLeftVolumeTable[AKAO_PAN_CENTER]) >> 15;
            break;
        }
    }
    if (channel->updateFlags & AKAO_UPDATE_SIDE_CHAIN_PITCH) {
        sample = channel[-1].voiceAttr.pitch + channel->vibratoPitch + (channel->pitchSlide >> 16);
        if (channel->playingType != AKAO_MENU) {
            modulation = (channel->pitchMulSound >> 8) & 0xFF;
            if (modulation) {
                if (modulation < 0x80) {
                    sample += (sample * modulation) >> 7;
                } else {
                    sample = (sample * modulation) >> 8;
                }
            }
        }
        channel->voiceAttr.pitch = sample & 0x3FFF;
        channel->voiceAttr.mask |= SPU_VOICE_PITCH;
    } else if (channel->voiceAttr.mask & SPU_VOICE_PITCH) {
        sample = channel->vibratoPitch + channel->basePitch + (channel->pitchSlide >> 16);
        if (channel->playingType != AKAO_MENU) {
            modulation = (channel->pitchMulSound >> 8) & 0xFF;
            if (modulation) {
                if (modulation < 0x80) {
                    sample += (sample * modulation) >> 7;
                } else {
                    sample = (sample * modulation) >> 8;
                }
            }
        }
        channel->voiceAttr.pitch = sample & 0x3FFF;
    }
}

// Splits the volume of a channel between its own voice and the overlay one by volBalance. The music may use the voices
// in free.
void AkaoUpdateChannelAndOvlParamsToSpu(AkaoChannel* channel, u32 free, u32 voice) {
    AkaoChannel* overlay;
    s16 vol;
    u16 balance;

    vol = channel->voiceAttr.vol_l;
    balance = AKAO_VOL_MAX - (channel->volBalance >> 8);
    channel->voiceAttr.vol_l = (vol * balance) >> 8;
    overlay = &g_Channels[channel->overlayChannelId];
    overlay->voiceAttr.vol_l = (vol * channel->volBalance) >> 16;
    vol = channel->voiceAttr.vol_r;
    channel->voiceAttr.vol_r = (vol * balance) >> 8;
    overlay->voiceAttr.vol_r = (vol * channel->volBalance) >> 16;
    overlay->voiceAttr.pitch = channel->voiceAttr.pitch;
    overlay->voiceAttr.mask |= channel->voiceAttr.mask;
    AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
    if (free & (1 << voice)) {
        AkaoUpdateChannelParamsToSpu(voice, &overlay->voiceAttr);
    }
}

// Sends the reverb depth, the noise clock and the changed parameters of all keyed voices to the SPU, then the keys on.
void AkaoUpdateKeysOn(void) {
    AkaoChannel* channel;
    s32 bit;
    u16 voice;
    u32 free;
    u32 active;
    u32 keyOn;
    s32 depth;
    u32 flags;
    u32 alt;

    keyOn = 0;
    if (g_AkaoBgmLanes->updateFlags & AKAO_UPDATE_REVERB) {
        g_ReverbAttr.mask = SPU_REV_DEPTHL | SPU_REV_DEPTHR;
        depth = g_AkaoBgmLanes->reverbDepth >> 16;
        if (g_AkaoReverbMul < 0x80) {
            depth += (depth * g_AkaoReverbMul) >> 7;
        } else {
            depth = (depth * g_AkaoReverbMul) >> 8;
        }
        if (g_AkaoReverbPan < AKAO_PAN_CENTER) {
            g_ReverbAttr.depth.left = depth;
            g_ReverbAttr.depth.right = depth - ((depth * (g_AkaoReverbPan ^ 0x3F)) >> 6);
        } else {
            g_ReverbAttr.depth.right = depth;
            g_ReverbAttr.depth.left = depth - ((depth * (g_AkaoReverbPan & 0x3F)) >> 6);
        }
        SpuSetReverbDepth(&g_ReverbAttr);
        g_AkaoBgmLanes->updateFlags ^= AKAO_UPDATE_REVERB;
    }
    if (g_AkaoBgmLanes->updateFlags & AKAO_UPDATE_NOISE_CLOCK) {
        SpuSetNoiseClock(g_AkaoSfxLanes->activeMask != 0 ? g_AkaoSfxLanes->noiseClock : g_AkaoBgmLanes[0].noiseClock);
        g_AkaoBgmLanes->updateFlags ^= AKAO_UPDATE_NOISE_CLOCK;
    }
    active = g_AkaoBgmLanes[1].activeMask;
    if (active) {
        bit = 1;
        voice = 0;
        channel = &g_Channels[AKAO_NUM_VOICES];
        free = ~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask) & g_Channel2VoiceMask;
        active &= free & g_AkaoBgmLanes[1].keyedMask;
        keyOn = free & g_AkaoBgmLanes[1].onMask;
        do {
            if (active & bit) {
                AkaoMusicUpdatePitchAndVol(channel, bit, voice);
                if (channel->voiceAttr.mask) {
                    flags = channel->updateFlags;
                    if (flags & AKAO_UPDATE_OVERLAY) {
                        AkaoUpdateChannelAndOvlParamsToSpu(channel, free, channel->overlayChannelId - AKAO_NUM_VOICES);
                    } else if (flags & AKAO_UPDATE_ALTERNATIVE) {
                        if (bit & g_AkaoBgmLanes[1].onMask) {
                            channel->updateFlags = flags ^ AKAO_UPDATE_ALT_KEYED;
                            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_ALL;
                        }
                        if (channel->updateFlags & AKAO_UPDATE_ALT_KEYED) {
                            alt = channel->alternativeVoice;
                            //! @bug sends nothing if a sound has that voice, the first slot falls back to its own one
                            if (free & (1 << alt)) {
                                AkaoUpdateChannelParamsToSpu(alt, &channel->voiceAttr);
                                if (keyOn & bit) {
                                    keyOn |= 1 << channel->alternativeVoice;
                                    keyOn &= ~bit;
                                }
                            }
                        } else {
                            AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
                        }
                    } else {
                        AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
                    }
                }
                active ^= bit;
            }
            bit <<= 1;
            channel++;
            voice++;
        } while (active);
        g_AkaoBgmLanes[1].onMask = 0;
    }
    active = g_AkaoBgmLanes->activeMask;
    if (active) {
        bit = 1;
        voice = 0;
        channel = g_Channels;
        free = ~(g_Channel2VoiceMask | g_AkaoSfxLanes->activeMask | g_AkaoStreamMask);
        active &= free & g_AkaoBgmLanes->keyedMask;
        keyOn |= free & g_AkaoBgmLanes->onMask;
        do {
            if (active & bit) {
                AkaoMusicUpdatePitchAndVol(channel, bit, voice);
                if (channel->voiceAttr.mask) {
                    if (bit & g_AkaoMuteMusicMask) {
                        channel->voiceAttr.vol_r = 0;
                        channel->voiceAttr.vol_l = 0;
                    }
                    flags = channel->updateFlags;
                    if (flags & AKAO_UPDATE_OVERLAY) {
                        AkaoUpdateChannelAndOvlParamsToSpu(channel, free, channel->overlayChannelId);
                    } else if (flags & AKAO_UPDATE_ALTERNATIVE) {
                        if (bit & g_AkaoBgmLanes->onMask) {
                            channel->updateFlags = flags ^ AKAO_UPDATE_ALT_KEYED;
                            channel->voiceAttr.mask |= AKAO_UPDATE_SPU_ALL;
                        }
                        if ((channel->updateFlags & AKAO_UPDATE_ALT_KEYED) &&
                            (free & (1 << (alt = channel->alternativeVoice)))) {
                            AkaoUpdateChannelParamsToSpu(alt, &channel->voiceAttr);
                            if (keyOn & bit) {
                                keyOn |= 1 << channel->alternativeVoice;
                                keyOn &= ~bit;
                            }
                        } else {
                            AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
                        }
                    } else {
                        AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
                    }
                }
                active ^= bit;
            }
            bit <<= 1;
            channel++;
            voice++;
        } while (active);
        g_AkaoBgmLanes->onMask = 0;
    }
    active = g_AkaoSfxLanes->activeMask;
    if (active) {
        bit = 1 << AKAO_FIRST_SFX_VOICE;
        channel = &g_Channels[AKAO_SFX_SLOT_0];
        keyOn |= g_AkaoSfxLanes->onMask;
        active &= g_AkaoSfxLanes->keyedMask;
        do {
            if (active & bit) {
                AkaoSoundUpdatePitchAndVol(channel, bit);
                active ^= bit;
                if (channel->voiceAttr.mask) {
                    AkaoUpdateChannelParamsToSpu(channel->voiceAttr.voice_id, &channel->voiceAttr);
                }
            }
            bit <<= 1;
            channel++;
        } while (active);
        g_AkaoSfxLanes->onMask = 0;
    }
    if (keyOn) {
        SpuSetKey(SPU_ON, keyOn);
    }
}

void AkaoCollectChannelsVoicesMask(AkaoChannel* channel, u32* outMask, u32 active, u32 filter) {
    u32 bit;
    u32 voice;
    u16 id;

    bit = 1;
    *outMask |= active;
    while (active) {
        if (active & bit) {
            if (channel->updateFlags & AKAO_UPDATE_OVERLAY) {
                id = channel->overlayChannelId;
                if (channel->overlayChannelId >= AKAO_NUM_VOICES) {
                    id -= AKAO_NUM_VOICES;
                }
                voice = 1 << id;
                if (filter & voice) {
                    *outMask |= voice;
                }
            } else if (channel->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
                voice = 1 << channel->alternativeVoice;
                if (filter & voice) {
                    *outMask |= voice;
                }
            }
            active ^= bit;
        }
        bit <<= 1;
        channel++;
    }
}

void AkaoUpdateKeysOff(void) {
    u32 voices;
    u32 free;
    u32 active;

    voices = 0;
    if (g_AkaoBgmLanes[1].activeMask) {
        active = g_AkaoBgmLanes[1].offMask & g_Channel2VoiceMask & ~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask);
        if (active) {
            AkaoCollectChannelsVoicesMask(&g_Channels[AKAO_NUM_VOICES], &voices, active,
                                          ~(g_AkaoSfxLanes->activeMask | g_AkaoStreamMask));
        }
        g_AkaoBgmLanes[1].offMask = 0;
    }
    if (g_AkaoBgmLanes->activeMask) {
        free = ~(g_Channel2VoiceMask | g_AkaoSfxLanes->activeMask | g_AkaoStreamMask);
        active = free & g_AkaoBgmLanes->offMask;
        if (active) {
            AkaoCollectChannelsVoicesMask(g_Channels, &voices, active, free);
        }
        g_AkaoBgmLanes->offMask = 0;
    }
    voices |= g_AkaoSfxLanes->offMask;
    g_AkaoSfxLanes->offMask = 0;
    if (voices) {
        SpuSetKey(SPU_OFF, voices);
    }
}

void AkaoUpdateNoiseVoices(void) {
    u32 voices;
    u32 free;
    u32 active;

    voices = 0;
    active = g_AkaoBgmLanes[1].noiseMask & g_Channel2VoiceMask & ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
    if (active) {
        AkaoCollectChannelsVoicesMask(&g_Channels[AKAO_NUM_VOICES], &voices, active,
                                      ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask));
    }
    free = ~(g_Channel2VoiceMask | g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
    active = free & g_AkaoBgmLanes->noiseMask;
    if (active) {
        AkaoCollectChannelsVoicesMask(g_Channels, &voices, active, free);
    }
    voices |= g_AkaoSfxLanes->noiseMask;
    SpuSetNoiseVoice(SPU_ON, voices);
    voices ^= AKAO_VOICES_ALL;
    SpuSetNoiseVoice(SPU_OFF, voices);
}

void AkaoUpdateReverbVoices(void) {
    u32 voices;
    u32 free;
    u32 active;

    voices = 0;
    active = g_AkaoBgmLanes[1].reverbMask & g_Channel2VoiceMask & ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
    if (active) {
        AkaoCollectChannelsVoicesMask(&g_Channels[AKAO_NUM_VOICES], &voices, active,
                                      ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask));
    }
    if (g_AkaoControlFlags & AKAO_CONTROL_REVERB_ENABLE) {
        voices = AKAO_VOICES_ALL;
    } else {
        free = ~(g_Channel2VoiceMask | g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
        active = free & g_AkaoBgmLanes->reverbMask;
        if (active) {
            AkaoCollectChannelsVoicesMask(g_Channels, &voices, active, free);
        }
    }
    voices |= g_AkaoSfxLanes->reverbMask;
    SpuSetReverbVoice(SPU_ON, voices);
    voices ^= AKAO_VOICES_ALL;
    SpuSetReverbVoice(SPU_OFF, voices);
}

void AkaoUpdatePitchLfoVoices(void) {
    u32 voices;
    u32 free;
    u32 active;

    voices = 0;
    active = g_AkaoBgmLanes[1].pitchLfoMask & g_Channel2VoiceMask & ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
    if (active) {
        AkaoCollectChannelsVoicesMask(&g_Channels[AKAO_NUM_VOICES], &voices, active,
                                      ~(g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask));
    }
    free = ~(g_Channel2VoiceMask | g_AkaoSfxLanes[0].activeMask | g_AkaoStreamMask);
    active = free & g_AkaoBgmLanes->pitchLfoMask;
    if (active) {
        AkaoCollectChannelsVoicesMask(g_Channels, &voices, active, free);
    }
    voices |= g_AkaoSfxLanes->pitchLfoMask;
    SpuSetPitchLFOVoice(SPU_ON, voices);
    voices ^= AKAO_VOICES_ALL;
    SpuSetPitchLFOVoice(SPU_OFF, voices);
}

// Root counter 2 interrupt handler: runs one update per elapsed tick, twice as many with AKAO_CONTROL_FAST_FORWARD.
s32 AkaoMain(void) {
    s32 rcnt;
    u32 hcount;
    u16 ticks;

    rcnt = GetRCnt(RCntCNT2);
    hcount = VSync(1);
    if (hcount < g_AkaoLastHcount) {
        g_AkaoLastHcount = 0;
    }
    ticks = (hcount - g_AkaoLastHcount) / AKAO_HCOUNT_PER_TICK;
    if (ticks == 0 || ticks > AKAO_MAX_TICKS) {
        ticks = 1;
    }
    g_AkaoLastHcount = hcount;
    hcount = ticks; // the result
    if (g_AkaoControlFlags & AKAO_CONTROL_FAST_FORWARD) {
        ticks <<= 1;
    }
    while (ticks) {
        ticks--;
        AkaoMainUpdate();
    }
    rcnt = GetRCnt(RCntCNT2) - rcnt;
    if (rcnt <= 0) {
        rcnt += AKAO_TIMER_TARGET;
    }
    g_AkaoUpdateTimes[0] = g_AkaoUpdateTimes[1];
    g_AkaoUpdateTimes[1] = g_AkaoUpdateTimes[2];
    g_AkaoUpdateTimes[2] = g_AkaoUpdateTimes[3];
    g_AkaoUpdateTimes[3] = rcnt;
    g_AkaoUpdateTimeTotal = g_AkaoUpdateTimes[0] + g_AkaoUpdateTimes[1] + g_AkaoUpdateTimes[2] + rcnt;
    return hcount;
}

void AkaoUpdateGlobalSlides(void) {
    s32 value;
    s16 cdSteps;
    u16 fadeSteps;
    u32 mask, active;
    AkaoChannel* channel;
    AkaoChannel* sound;
    u32* config;
    AkaoChannel* newChannel;
    AkaoChannel* oldChannel;
    AkaoCrossfade* state;

    g_AkaoSlideTick++;
    if (g_AkaoSlideTick & 3) {
        return;
    }
    cdSteps = g_AkaoCdVolSlideSteps;
    if (cdSteps) {
        g_AkaoCdVolSlideSteps = cdSteps - 1;
        g_AkaoCdVol.value += g_AkaoCdVolSlideStep;
        AkaoUpdateCdVolume();
    }
    if (!(g_AkaoControlFlags & AKAO_CONTROL_PAUSE_MUSIC_UPDATE)) {
        if (g_AkaoVolMulMusicSlideSteps) {
            g_AkaoVolMulMusicSlideSteps--;
            value = g_AkaoVolMulMusic + g_AkaoVolMulMusicSlideStep;
            if (!g_AkaoVolMulMusicSlideSteps && !(value & (AKAO_VOL_MAX << 16)) && g_AkaoVolMulMusicSlideStep < 0) {
                AkaoMusicStopChannels12();
            } else if ((value & (AKAO_VOL_MAX << 16)) != (g_AkaoVolMulMusic & (AKAO_VOL_MAX << 16))) {
                AkaoMusicVolUpdate();
            }
            g_AkaoVolMulMusic = value;
        }
        if (g_AkaoTempoMulMusicSlideSteps) {
            g_AkaoTempoMulMusicSlideSteps--;
            g_AkaoTempoMulMusic += g_AkaoTempoMulMusicSlideStep;
        }
        if (g_AkaoPitchMulMusicSlideSteps) {
            g_AkaoPitchMulMusicSlideSteps--;
            value = g_AkaoPitchMulMusic + g_AkaoPitchMulMusicSlideStep;
            if ((value & 0xFF0000) != (g_AkaoPitchMulMusic & 0xFF0000)) {
                mask = AKAO_NUM_VOICES; // a counter here
                channel = g_Channels;
                do {
                    mask--;
                    channel->voiceAttr.mask |= SPU_VOICE_PITCH;
                    channel++;
                } while (mask);
            }
            g_AkaoPitchMulMusic = value;
        }
    }
    active = g_AkaoSfxLanes->activeMask;
    if (active) {
        sound = &g_Channels[AKAO_SFX_SLOT_0];
        mask = 1 << AKAO_FIRST_SFX_VOICE;
        channel = &g_Channels[AKAO_SFX_SLOT_0];
        do {
            if (active & mask) {
                if (channel->volBalanceSlideSteps) {
                    channel->volBalanceSlideSteps--;
                    value = channel->volBalance + channel->volBalanceSlideStep;
                    if (!channel->volBalanceSlideSteps && !(value & 0xFF00) && channel->volBalanceSlideStep < 0) {
                        g_AkaoSfxLanes->offMask |= mask;
                        g_AkaoSfxLanes->onMask &= ~mask;
                        g_AkaoSfxLanes->keyedMask &= ~mask;
                        sound->akaoSequencePointer = g_AkaoDummyStopSequence;
                    } else if ((value & 0xFF00) != (channel->volBalance & 0xFF00)) {
                        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
                    }
                    channel->volBalance = value;
                }
                if (channel->volPanSlideSteps) {
                    channel->volPanSlideSteps--;
                    value = channel->volPan + channel->volPanSlideStep;
                    if ((value & 0xFF00) != (channel->volPan & 0xFF00)) {
                        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
                    }
                    channel->volPan = value;
                }
                if (channel->pitchMulSoundSlideSteps) {
                    channel->pitchMulSoundSlideSteps--;
                    value = channel->pitchMulSound + channel->pitchMulSoundSlideStep;
                    if ((value & 0xFF00) != (channel->pitchMulSound & 0xFF00)) {
                        channel->voiceAttr.mask |= SPU_VOICE_PITCH;
                    }
                    channel->pitchMulSound = value;
                }
                active ^= mask;
            }
            mask <<= 1;
            channel++;
            sound++;
        } while (active);
    }
    if (g_AkaoCrossfade[0].steps) {
        sound = &g_Channels[AKAO_NUM_VOICES];
        state = g_AkaoCrossfade;
        mask = 1;
        // config is one word into the second music slot, config - 1 the slot itself: needed by the compiler.
        config = &g_AkaoBgmLanes[1].activeMask;
        newChannel = &sound[-AKAO_NUM_VOICES];
        oldChannel = sound;
        do {
            if (state->steps) {
                state->steps--;
                state->volume += state->volumeStep;
                oldChannel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
                newChannel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
                if (!state->steps && (mask & g_Channel2VoiceMask)) {
                    g_Channel2VoiceMask ^= mask;
                    if (mask & ((AkaoChannelConfig*)(config - 1))->activeMask) {
                        AkaoOp_A0_FinishChannel(sound, (AkaoChannelConfig*)(config - 1), mask);
                        ((AkaoChannelConfig*)(config - 1))->onMask &= ~mask;
                        ((AkaoChannelConfig*)(config - 1))->keyedMask &= ~mask;
                        ((AkaoChannelConfig*)(config - 1))->offMask |= mask;
                    }
                    if (mask & g_AkaoBgmLanes[0].activeMask) {
                        newChannel->voiceAttr.mask |= (AKAO_UPDATE_SPU_BASE | SPU_VOICE_PITCH);
                        ((AkaoChannelConfig*)(config - 1))[-1].onMask |=
                            mask & ((AkaoChannelConfig*)(config - 1))[-1].keyedMask;
                    }
                    fadeSteps = g_AkaoMusicFadeSteps;
                    state->volumeStep = AKAO_FADE_FULL / fadeSteps;
                    state->steps = fadeSteps;
                }
                mask <<= 1;
                oldChannel++;
                sound++;
                newChannel++;
                state++;
            } else {
                break;
            }
        } while (mask & AKAO_VOICES_ALL);
    }
}

// One sequencer update: sends the voices and keys on of the previous one, advances the music and the sound effects by a
// tick when their tempo says so, runs the queued commands and the global slides, then sends the keys off.
void AkaoMainUpdate(void) {
    AkaoChannel* channel;
    u32 active;
    u32 mask;
    u32 tempo;
    u32 mul;
    u16 length;

    AkaoUpdateKeysOn();

    active = g_AkaoBgmLanes->activeMask;
    if (active) {
        mul = FIXED_U8(g_AkaoTempoMulMusic);
        tempo = FIXED_HI(g_AkaoBgmLanes->tempo);
        if (mul) {
            if (mul < 0x80) {
                tempo += (tempo * mul) >> 7;
            } else {
                tempo = (tempo * mul) >> 8;
            }
        }
        g_AkaoBgmLanes->tempoUpdate += tempo;
        if ((g_AkaoBgmLanes->tempoUpdate & 0xFFFF0000) || (g_AkaoControlFlags & AKAO_CONTROL_FAST_FORWARD)) {
            mask = 1;
            channel = g_Channels;
            g_AkaoBgmLanes->tempoUpdate &= 0xFFFF;
            g_AkaoMusicSlot = 0;
            do {
                if (active & mask) {
                    length = channel->length - AKAO_LENGTH(1, 1);
                    channel->length = length;
                    if (!(length & 0xFF)) {
                        AkaoExecuteSequence(channel, g_AkaoBgmLanes, mask);
                    } else if (!(length & 0xFF00)) {
                        channel->length = length | AKAO_LENGTH(0, 1);
                        g_AkaoBgmLanes->offMask |= mask;
                        g_AkaoBgmLanes->keyedMask &= ~mask;
                    }
                    AkaoMusicUpdateSlideAndDelay(channel, g_AkaoBgmLanes, mask);
                    active ^= mask;
                }
                channel++;
                mask <<= 1;
            } while (active);
            if (g_AkaoBgmLanes->tempoSlideSteps) {
                g_AkaoBgmLanes->tempoSlideSteps--;
                g_AkaoBgmLanes->tempo += g_AkaoBgmLanes[0].tempoSlideStep;
            }
            if (g_AkaoBgmLanes->reverbDepthSlideSteps) {
                g_AkaoBgmLanes->reverbDepthSlideSteps--;
                g_AkaoBgmLanes->reverbDepth += g_AkaoBgmLanes[0].reverbDepthSlideStep;
                g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_REVERB;
            }
            if (g_AkaoBgmLanes->ticksPerBeat) {
                if (++g_AkaoBgmLanes->tickCur == g_AkaoBgmLanes->ticksPerBeat) {
                    g_AkaoBgmLanes->tickCur = 0;
                    if (++g_AkaoBgmLanes->beatCur == g_AkaoBgmLanes[0].beatsPerMeasure) {
                        g_AkaoBgmLanes->beatCur = 0;
                        g_AkaoBgmLanes->measureNumber++;
                    }
                }
            }
        }
    }

    active = g_AkaoBgmLanes[1].activeMask;
    if (active) {
        mul = FIXED_U8(g_AkaoTempoMulMusic);
        tempo = FIXED_HI(g_AkaoBgmLanes[1].tempo);
        if (mul) {
            if (mul < 0x80) {
                tempo += (tempo * mul) >> 7;
            } else {
                tempo = (tempo * mul) >> 8;
            }
        }
        g_AkaoBgmLanes[1].tempoUpdate += tempo;
        if ((g_AkaoBgmLanes[1].tempoUpdate & 0xFFFF0000) || (g_AkaoControlFlags & AKAO_CONTROL_FAST_FORWARD)) {
            g_AkaoBgmLanes[1].tempoUpdate &= 0xFFFF;
            g_AkaoMusicSlot = 1;
            mask = 1;
            channel = &g_Channels[AKAO_NUM_VOICES];
            do {
                if (active & mask) {
                    length = channel->length - AKAO_LENGTH(1, 1);
                    channel->length = length;
                    if ((length & 0xFF) == 0) {
                        AkaoExecuteSequence(channel, &g_AkaoBgmLanes[1], mask);
                    } else if ((length & 0xFF00) == 0) {
                        channel->length = length | AKAO_LENGTH(0, 1);
                        g_AkaoBgmLanes[1].offMask |= mask;
                        g_AkaoBgmLanes[1].keyedMask &= ~mask;
                    }
                    AkaoMusicUpdateSlideAndDelay(channel, &g_AkaoBgmLanes[1], mask);
                    active ^= mask;
                }
                channel++;
                mask <<= 1;
            } while (active);
            if (g_AkaoBgmLanes[1].tempoSlideSteps) {
                g_AkaoBgmLanes[1].tempoSlideSteps--;
                g_AkaoBgmLanes[1].tempo += g_AkaoBgmLanes[1].tempoSlideStep;
            }
        }
    }

    active = g_AkaoSfxLanes->activeMask;
    if (active) {
        g_AkaoSfxLanes->tempoUpdate += FIXED_HI(g_AkaoSfxLanes->tempo);
        if ((g_AkaoSfxLanes->tempoUpdate & 0xFFFF0000) || (g_AkaoControlFlags & AKAO_CONTROL_FAST_FORWARD)) {
            g_AkaoSfxLanes->tempoUpdate &= 0xFFFF;
            mask = 1 << AKAO_FIRST_SFX_VOICE;
            channel = &g_Channels[AKAO_SFX_SLOT_0];
            while (active) {
                if (active & mask) {
                    if (!(g_AkaoControlFlags & AKAO_CONTROL_PAUSE_SFX) || channel->playingType == AKAO_MENU) {
                        channel->sfxTicks++;
                        length = channel->length - AKAO_LENGTH(1, 1);
                        channel->length = length;
                        if ((length & 0xFF) == 0) {
                            AkaoExecuteSequence(channel, g_AkaoBgmLanes, mask);
                        } else if ((length & 0xFF00) == 0) {
                            channel->length = length | AKAO_LENGTH(0, 1);
                            g_AkaoSfxLanes->offMask |= mask;
                            g_AkaoSfxLanes->keyedMask &= ~mask;
                        }
                        AkaoSoundUpdateSlideAndDelay(channel, mask);
                    }
                    active ^= mask;
                }
                channel++;
                mask <<= 1;
            }
        }
    }

    if (g_AkaoBgmLanes->pauseMusic) {
        AkaoCmd_9B_PauseMusic(&g_AkaoCmd);
        g_AkaoBgmLanes->pauseMusic = 0;
    }
    AkaoExecuteCommandsQueue();
    AkaoUpdateGlobalSlides();
    AkaoUpdateKeysOff();
}

void AkaoExecuteSequence(AkaoChannel* channel, AkaoChannelConfig* config, u32 mask) {
    AkaoDrumKey* drum;
    u32 opcode;
    u32 value;
    u32 amplitude;
    u32 base;
    u32 target;
    u16 length;
    u16 octave;
    u16 id;
    u8 key;

    do {
        key = *channel->akaoSequencePointer++;
        opcode = key;
        if (opcode >= AKAO_OP_FINISH_CHANNEL) {
            g_AkaoOpcodeHandler[opcode - AKAO_OP_FINISH_CHANNEL](channel, config, mask);
        } else {
            break;
        }
    } while (opcode != AKAO_OP_FINISH_CHANNEL);
    if (opcode == AKAO_OP_FINISH_CHANNEL) {
        return;
    }

    value = AkaoGetNextNote(channel);
    if (channel->lengthFixed) {
        channel->length = (channel->lengthFixed << 8) + channel->lengthFixed;
    }
    length = channel->length;
    if (length & 0xFF) {
        if (value >= AKAO_OP_REST ||
            (value < AKAO_OP_TIE && !(channel->sfxMask & (AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH)))) {
            channel->length = length - AKAO_LENGTH(0, 2);
        }
    } else {
        length = g_AkaoLengthTable[(u8)(opcode % 11)];
        if ((value < AKAO_OP_TIE || value >= AKAO_OP_REST) &&
            !(channel->sfxMask & (AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH))) {
            length -= AKAO_LENGTH(0, 2);
        }
        channel->length = length;
    }
    channel->lengthStored = channel->length & 0xFF;

    if (key >= AKAO_OP_REST) {
        channel->portamentoSteps = 0;
        channel->vibratoPitch = 0;
        channel->tremoloVol = 0;
        channel->sfxMask &= ~AKAO_SFX_LEGATO_PREV;
        return;
    }
    if (key < AKAO_OP_TIE) {
        key /= 11;
        if (channel->updateFlags & AKAO_UPDATE_DRUM_MODE) {
            if (channel->playingType == AKAO_MUSIC) {
                config->onMask |= mask;
            } else {
                g_AkaoSfxLanes->onMask |= mask;
            }
            drum = channel->drumKeys;
            drum += key % 12;
            if (drum->instrument != channel->currentInstrument) {
                channel->currentInstrument = drum->instrument;
                channel->voiceAttr.addr = g_AkaoInstrument[drum->instrument].addr;
                channel->voiceAttr.loop_addr = g_AkaoInstrument[drum->instrument].loopAddr;
                channel->voiceAttr.ar = g_AkaoInstrument[drum->instrument].ar;
                channel->voiceAttr.dr = g_AkaoInstrument[drum->instrument].dr;
                channel->voiceAttr.sl = g_AkaoInstrument[drum->instrument].sl;
                channel->voiceAttr.sr = g_AkaoInstrument[drum->instrument].sr;
                channel->voiceAttr.a_mode = g_AkaoInstrument[drum->instrument].aMode;
                channel->voiceAttr.s_mode = g_AkaoInstrument[drum->instrument].sMode;
                if (!(channel->updateFlags & AKAO_UPDATE_ALTERNATIVE)) {
                    channel->voiceAttr.rr = g_AkaoInstrument[drum->instrument].rr;
                    channel->voiceAttr.r_mode = g_AkaoInstrument[drum->instrument].rMode;
                    channel->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE;
                } else {
                    channel->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE_WOR;
                }
            }
            value = g_AkaoInstrument[drum->instrument].pitch[drum->key % 12];
            octave = drum->key / 12;
            if (octave >= 7) {
                value <<= octave - 6;
            } else if (octave < 6) {
                value >>= 6 - octave;
            }
            channel->volumeLevel = (drum->volume[0] + (drum->volume[1] << 8)) << 16;
            channel->volPan = drum->pan << 8;
        } else {
            key += channel->octave * 12;
            if (channel->portamentoSteps && channel->keyStored) {
                target = key + channel->transpose;
                key = channel->keyStored + channel->transposeStored;
                channel->pitchSlideSteps = channel->portamentoSteps;
                channel->keyAdd = target - channel->keyStored - channel->transposeStored;
                channel->key = channel->keyStored - (channel->transpose - channel->transposeStored);
            } else {
                channel->key = key;
                key += channel->transpose;
            }
            octave = key / 12;
            key %= 12;
            if (!(channel->sfxMask & AKAO_SFX_LEGATO_PREV)) {
                if (channel->playingType == AKAO_MUSIC) {
                    config->onMask |= mask;
                    if (channel->updateFlags & AKAO_UPDATE_OVERLAY) {
                        id = channel->overlayChannelId;
                        if (channel->overlayChannelId >= AKAO_NUM_VOICES) {
                            id -= AKAO_NUM_VOICES;
                        }
                        config->onMask |= 1 << id;
                    }
                } else {
                    g_AkaoSfxLanes->onMask |= mask;
                }
                channel->pitchSlideStepsCur = 0;
            }
            value = g_AkaoInstrument[channel->currentInstrument].pitch[key];
            if (octave >= 7) {
                value <<= octave - 6;
            } else if (octave < 6) {
                value >>= 6 - octave;
            }
        }
        if (channel->playingType == AKAO_MUSIC) {
            config->keyedMask |= mask;
        } else {
            g_AkaoSfxLanes->keyedMask |= mask;
        }
        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE | SPU_VOICE_PITCH;
        if (channel->fineTuning) {
            if (channel->fineTuning > 0) {
                value += (value * channel->fineTuning) >> 7;
            } else {
                value += (value * channel->fineTuning) >> 8;
            }
            value &= 0xFFFF;
        }
        channel->basePitch = value;
        if (channel->updateFlags & AKAO_UPDATE_VIBRATO) {
            amplitude = (channel->vibratoDepth & 0x7F00) >> 8;
            if (channel->vibratoDepth & 0x8000) {
                base = (amplitude * value) >> 7;
            } else {
                base = (amplitude * ((value * 15) >> 8)) >> 7;
            }
            channel->vibratoBase = base;
            channel->vibratoWave = g_AkaoWaveTableKey[channel->vibratoType];
            channel->vibratoDelayCur = channel->vibratoDelay;
            channel->vibratoRateCur = 1;
        }
        if (channel->updateFlags & AKAO_UPDATE_TREMOLO) {
            channel->tremoloWave = g_AkaoWaveTableKey[channel->tremoloType];
            channel->tremoloDelayCur = channel->tremoloDelay;
            channel->tremoloRateCur = 1;
        }
        if (channel->updateFlags & AKAO_UPDATE_PAN_LFO) {
            channel->panLfoWave = g_AkaoWaveTableKey[channel->panLfoType];
            channel->panLfoRateCur = 1;
        }
        channel->vibratoPitch = 0;
        channel->tremoloVol = 0;
        channel->pitchSlide = 0;
    }

    channel->sfxMask = (channel->sfxMask & ~AKAO_SFX_LEGATO_PREV) | ((channel->sfxMask & AKAO_SFX_LEGATO) << 1);
    if (channel->keyAdd) {
        channel->key += channel->keyAdd;
        key = channel->key + channel->transpose;
        if (channel->playingType == AKAO_MUSIC) {
            value = g_AkaoInstrument[channel->currentInstrument].pitch[key % 12];
            if (channel->fineTuning) {
                if (channel->fineTuning > 0) {
                    value += (value * channel->fineTuning) >> 7;
                } else {
                    value += (value * channel->fineTuning) >> 8;
                }
                value &= 0xFFFF;
            }
            value <<= 16;
        } else {
            value = g_AkaoInstrument[channel->currentInstrument].pitch[key % 12] << 16;
        }
        key /= 12;
        if (key > 6) {
            value <<= key - 6;
        } else if (key < 6) {
            value >>= 6 - key;
        }
        channel->pitchSlideStepsCur = channel->pitchSlideSteps;
        channel->pitchSlideStep =
            (s32)(value - ((channel->basePitch << 16) + channel->pitchSlide)) / channel->pitchSlideStepsCur;
        channel->keyAdd = 0;
    }
    channel->keyStored = channel->key;
    channel->transposeStored = channel->transpose;
}

void AkaoInstrInit(AkaoChannel* channel, u16 instrument) {
    AkaoInstrument* instr;

    channel->currentInstrument = instrument;
    instr = &g_AkaoInstrument[instrument];
    channel->voiceAttr.addr = instr->addr;
    channel->voiceAttr.loop_addr = instr->loopAddr;
    channel->voiceAttr.a_mode = instr->aMode;
    channel->voiceAttr.s_mode = instr->sMode;
    channel->voiceAttr.r_mode = instr->rMode;
    channel->voiceAttr.ar = instr->ar;
    channel->voiceAttr.dr = instr->dr;
    channel->voiceAttr.sl = instr->sl;
    channel->voiceAttr.sr = instr->sr;
    channel->voiceAttr.rr = instr->rr;
    channel->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE;
}

// Follows the jumps and loops of the sequence to the next note, tie or rest without running it. Meeting a rest or
// the end of legato, full length or portamento on the way ends all three already here.
u8 AkaoGetNextNote(AkaoChannel* channel) {
    u8* sequence;
    u16 loopId;
    u32 opcode;
    u32 length;
    u16 param;

    sequence = channel->akaoSequencePointer;
    loopId = channel->loopId;
    while (1) {
        opcode = *sequence;
        if (opcode < AKAO_OP_FIRST_UNUSED) {
            if (opcode >= AKAO_OP_REST) {
                channel->portamentoSteps = 0;
                channel->sfxMask &= ~(AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH);
            }
            return *sequence;
        }
        if (opcode < AKAO_OP_FINISH_CHANNEL) {
            return AKAO_OP_FINISH_CHANNEL;
        }
        length = g_AkaoOpcodeLength[opcode - AKAO_OP_FINISH_CHANNEL];
        if (length) {
            sequence += length;
        } else {
            switch (opcode) {
            case AKAO_OP_LOOP_RETURN_TIMES:
                sequence++;
                if (*sequence == channel->loopTimes[loopId] + 1) {
                    sequence++;
                    loopId = (loopId - 1) & 3;
                } else {
                    sequence = channel->loopPoint[loopId];
                }
                break;
            case AKAO_OP_LOOP_RETURN:
                sequence = channel->loopPoint[loopId];
                break;
            case AKAO_OP_LOOP_JUMP_TIMES: //! @bug leaves the loop as well, unlike its handler
            case AKAO_OP_LOOP_BREAK_TIMES:
                sequence++;
                if (*sequence == channel->loopTimes[loopId] + 1) {
                    sequence++;
                    param = *sequence++;
                    param += *sequence++ << 8;
                    loopId = (loopId - 1) & 3;
                    sequence += (s16)param;
                } else {
                    sequence += 3;
                }
                break;
            case AKAO_OP_SFX_RESET:
            case AKAO_OP_LEGATO_OFF:
            case AKAO_OP_FULL_LENGTH_OFF:
            case AKAO_OP_PORTAMENTO_OFF:
                sequence++;
                channel->portamentoSteps = 0;
                channel->sfxMask &= ~(AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH);
                break;
            case AKAO_OP_JUMP:
                sequence++;
                param = *sequence++;
                param += *sequence++ << 8;
                sequence += (s16)param;
                break;
            case AKAO_OP_JUMP_CONDITIONAL:
                sequence++;
                param = *sequence++;
                //! @bug takes the condition of the first slot for the second one too
                if (g_AkaoBgmLanes[0].condition >= param) {
                    param = *sequence++;
                    param += *sequence++ << 8;
                    sequence += (s16)param;
                } else {
                    sequence += 2;
                }
                break;
            default:
                channel->portamentoSteps = 0;
                channel->sfxMask &= ~(AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH);
                return AKAO_OP_FINISH_CHANNEL;
            }
        }
    }
}

// AKAO_OP_LOOP_RETURN if the sequence loops forever, AKAO_OP_FINISH_CHANNEL if anything else ends the scan.
static u8 AkaoScanSequenceTerminator(u8** seqPtr) {
    u8 expected;
    u8 len;
    u8 opcode;
    u8* data;

    data = *seqPtr;
    expected = AKAO_OP_LOOP_RETURN;
    do {
        opcode = *data;
        len = g_AkaoOpcodeSize[opcode];
        data += len;
    } while (len);
    return opcode == expected ? AKAO_OP_LOOP_RETURN : AKAO_OP_FINISH_CHANNEL;
}

// Sequence opcodes, called through g_AkaoOpcodeHandler

void AkaoOp_E8_Tempo(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    config->tempo = *track->akaoSequencePointer++ << 16;
    config->tempo |= *track->akaoSequencePointer++ << 24;
    config->tempoSlideSteps = 0;
}

void AkaoOp_E9_TempoSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 steps, tempo;

    steps = *track->akaoSequencePointer++;
    config->tempoSlideSteps = steps;
    if (steps == 0) {
        config->tempoSlideSteps = 256;
    }
    tempo = *track->akaoSequencePointer++ << 16;
    tempo |= *track->akaoSequencePointer++ << 24;
    config->tempo &= 0xFFFF0000;
    config->tempoSlideStep = (tempo - config->tempo) / config->tempoSlideSteps;
}

static void AkaoOp_EA_ReverbDepth(AkaoChannel* track, AkaoChannelConfig* config) {
    s32 depth;

    depth = *track->akaoSequencePointer++ << 16;
    depth |= *track->akaoSequencePointer++ << 24;
    config->updateFlags |= AKAO_UPDATE_REVERB;
    config->reverbDepth = depth;
    config->reverbDepthSlideSteps = 0;
}

void AkaoOp_EB_ReverbDepthSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 steps, depth;

    steps = *track->akaoSequencePointer++;
    config->reverbDepthSlideSteps = steps;
    if (steps == 0) {
        config->reverbDepthSlideSteps = 256;
    }
    depth = *track->akaoSequencePointer++ << 16;
    depth |= *track->akaoSequencePointer++ << 24;
    config->reverbDepth &= 0xFFFF0000;
    config->reverbDepthSlideStep = (depth - config->reverbDepth) / config->reverbDepthSlideSteps;
}

static void AkaoOp_A3_MasterVol(AkaoChannel* track) {
    track->volumeMultiplier = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoOp_A8_SetVol(AkaoChannel* track) {
    s32 volume = READ_S8(track->akaoSequencePointer);

    track->volSlideSteps = 0;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
    track->volumeLevel = volume << 23;
}

void AkaoOp_A9_SetVolSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 steps, slide;

    steps = *track->akaoSequencePointer++;
    track->volSlideSteps = steps;
    if (steps == 0) {
        track->volSlideSteps = 256;
    }
    slide = READ_S8(track->akaoSequencePointer) << 23;
    track->volumeLevel &= 0xFFFF0000;
    track->volSlideStep = (slide - track->volumeLevel) / track->volSlideSteps;
}

void AkaoOp_F4_OverlayVoiceOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 used, bit, inst1, inst2;
    u16 channelId;

    if (!(track->updateFlags & AKAO_UPDATE_OVERLAY)) {
        used = config->activeMask | config->overMask | config->altMask;
        channelId = g_AkaoMusicSlot ? AKAO_NUM_VOICES : 0;
        bit = 1;

        while (1) {
            if ((used & bit) == 0) {
                break;
            }

            channelId++;
            bit <<= 1;

            if ((bit & AKAO_VOICES_ALL) == 0) {
                return; //! @bug leaves the two instruments in the sequence, they are run as notes or opcodes
            }
        }
    } else {
        channelId = track->overlayChannelId;

        if (track->overlayChannelId >= AKAO_NUM_VOICES) {
            bit = 1 << (track->overlayChannelId - AKAO_NUM_VOICES);
        } else {
            bit = 1 << track->overlayChannelId;
        }
    }

    if (bit & AKAO_VOICES_ALL) {
        config->overMask |= bit;
        track->overlayChannelId = channelId;
        track->updateFlags |= AKAO_UPDATE_OVERLAY;

        inst1 = *track->akaoSequencePointer++;
        inst2 = *track->akaoSequencePointer++;

        AkaoInstrInit(track, inst1);
        AkaoInstrInit(&g_Channels[channelId], inst2);
    }
}

void AkaoOp_F5_OverlayVoiceOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u16 channelId;

    channelId = track->overlayChannelId;
    if (g_AkaoMusicSlot) {
        channelId -= AKAO_NUM_VOICES;
    }
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        track->updateFlags &= ~AKAO_UPDATE_OVERLAY;
        config->overMask &= ~(1 << channelId);
    }
}

static void AkaoOp_F6_OverlayVolBalance(AkaoChannel* track) {
    u8 balance = *track->akaoSequencePointer++;

    track->volBalanceSlideSteps = 0;
    track->volBalance = balance << 8;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
    }
}

void AkaoOp_F7_OverlayVolBalanceSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u8 steps;
    u8 target;
    s16 curr;

    steps = *track->akaoSequencePointer++;
    track->volBalanceSlideSteps = steps;
    if (steps == 0) {
        track->volBalanceSlideSteps = 256;
    }
    target = *track->akaoSequencePointer++;
    curr = track->volBalance & 0xFF00;
    track->volBalance = curr;
    track->volBalanceSlideStep = ((target << 8) - curr) / track->volBalanceSlideSteps;
}

static void AkaoOp_AA_SetPan(AkaoChannel* track) {
    track->volPan = *track->akaoSequencePointer++ << 8;
    track->volPanSlideSteps = 0;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoOp_AB_SetPanSlide(AkaoChannel* track) {
    u8 steps;
    u8 targetPan;
    u16 currPan;

    steps = *track->akaoSequencePointer++;
    track->volPanSlideSteps = steps;
    if (steps == 0) {
        track->volPanSlideSteps = 256;
    }
    targetPan = *track->akaoSequencePointer++;
    track->volPan &= 0xFF00;
    currPan = track->volPan;
    track->volPanSlideStep = ((targetPan << 8) - currPan) / track->volPanSlideSteps;
}

static void AkaoOp_A5_SetOctave(AkaoChannel* track) { track->octave = *track->akaoSequencePointer++; }

static void AkaoOp_A6_IncOctave(AkaoChannel* track) { track->octave = (track->octave + 1) & 0xF; }

static void AkaoOp_A7_DecOctave(AkaoChannel* track) { track->octave = (track->octave - 1) & 0xF; }

void AkaoOp_A1_LoadInstrument(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoInstrument* instr;
    u16 channelId;
    u8 id;

    channelId = track->overlayChannelId;
    id = *track->akaoSequencePointer++;
    if (g_AkaoMusicSlot) {
        channelId -= AKAO_NUM_VOICES;
    }
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        config->overMask &= ~(1 << channelId);
        track->updateFlags &= ~AKAO_UPDATE_OVERLAY;
    }
    if (track->playingType != AKAO_MUSIC || !(mask & config->keyedMask & g_AkaoSfxLanes->activeMask)) {
        track->voiceAttr.mask |= SPU_VOICE_PITCH;
        track->basePitch =
            (track->basePitch * g_AkaoInstrument[id].pitch[0]) / g_AkaoInstrument[track->currentInstrument].pitch[0];
    }
    if (track->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
        instr = &g_AkaoInstrument[id];
        track->currentInstrument = id;
        track->voiceAttr.addr = instr->addr;
        track->voiceAttr.loop_addr = instr->loopAddr;
        track->voiceAttr.ar = instr->ar;
        track->voiceAttr.dr = instr->dr;
        track->voiceAttr.sl = instr->sl;
        track->voiceAttr.sr = instr->sr;
        track->voiceAttr.a_mode = instr->aMode;
        track->voiceAttr.s_mode = instr->sMode;
        track->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE_WOR;
    } else {
        AkaoInstrInit(track, id);
    }
}

// The sample starts with the silent default sound and goes on with the loop of the instrument, without its attack.
void AkaoOp_F2_LoadInstrumentLoop(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoInstrument* instr;
    u8 id;

    id = *track->akaoSequencePointer++;
    instr = &g_AkaoInstrument[id];
    if (track->playingType != AKAO_MUSIC || !(mask & config->keyedMask & g_AkaoSfxLanes->activeMask)) {
        track->voiceAttr.mask |= SPU_VOICE_PITCH;
        track->basePitch = (track->basePitch * instr->pitch[0]) / g_AkaoInstrument[track->currentInstrument].pitch[0];
    }
    track->currentInstrument = id;
    track->voiceAttr.addr = AKAO_SPU_DEFAULT_SOUND;
    track->voiceAttr.loop_addr = instr->loopAddr;
    track->voiceAttr.ar = instr->ar;
    track->voiceAttr.dr = instr->dr;
    track->voiceAttr.sl = instr->sl;
    track->voiceAttr.sr = instr->sr;
    track->voiceAttr.a_mode = instr->aMode;
    track->voiceAttr.s_mode = instr->sMode;
    if (track->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
        track->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE_WOR;
    } else {
        track->voiceAttr.rr = instr->rr;
        track->voiceAttr.r_mode = instr->rMode;
        track->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE;
    }
}

void AkaoOp_B3_ResetAdsr(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoInstrument* instr;
    AkaoChannel* overlay;

    instr = &g_AkaoInstrument[track->currentInstrument];
    track->voiceAttr.ar = instr->ar;
    track->voiceAttr.dr = instr->dr;
    track->voiceAttr.sl = instr->sl;
    track->voiceAttr.sr = instr->sr;
    track->voiceAttr.rr = instr->rr;
    track->voiceAttr.a_mode = instr->aMode;
    track->voiceAttr.s_mode = instr->sMode;
    track->voiceAttr.r_mode = instr->rMode;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_ADSR;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        overlay = &g_Channels[track->overlayChannelId];
        overlay->voiceAttr.ar = track->voiceAttr.ar;
        overlay->voiceAttr.dr = track->voiceAttr.dr;
        overlay->voiceAttr.sl = track->voiceAttr.sl;
        overlay->voiceAttr.sr = track->voiceAttr.sr;
        overlay->voiceAttr.rr = track->voiceAttr.rr;
        overlay->voiceAttr.a_mode = track->voiceAttr.a_mode;
        overlay->voiceAttr.s_mode = track->voiceAttr.s_mode;
        overlay->voiceAttr.r_mode = track->voiceAttr.r_mode;
    }
}

static void AkaoOp_C0_TransposeAbsolute(AkaoChannel* track) { track->transpose = (s8)*track->akaoSequencePointer++; }

static void AkaoOp_C1_TransposeRelative(AkaoChannel* track) {
    track->transpose = (s8)*track->akaoSequencePointer++ + track->transpose;
}

void AkaoOp_A4_PitchBendSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u8 steps;

    steps = *track->akaoSequencePointer++;
    track->pitchSlideSteps = steps;
    if (steps == 0) {
        track->pitchSlideSteps = 256;
    }
    track->keyAdd = (s8)*track->akaoSequencePointer++;
}

static void AkaoOp_DA_PortamentoOn(AkaoChannel* track) {
    u8 steps = *track->akaoSequencePointer++;

    track->portamentoSteps = steps;
    if (steps == 0) {
        track->portamentoSteps = 256;
    }
    track->transposeStored = 0;
    track->keyStored = 0;
    track->sfxMask = AKAO_SFX_LEGATO;
}

static void AkaoOp_DB_PortamentoOff(AkaoChannel* track) { track->portamentoSteps = 0; }

static void AkaoOp_D8_FineTuningAbsolute(AkaoChannel* track) { track->fineTuning = (s8)*track->akaoSequencePointer++; }

static void AkaoOp_D9_FineTuningRelative(AkaoChannel* track) {
    track->fineTuning = (s8)*track->akaoSequencePointer++ + track->fineTuning;
}

void AkaoOp_B4_Vibrato(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u8 depth;
    u8 rate;
    s32 pitch;
    s32 amplitude;
    s32 base;

    track->updateFlags |= AKAO_UPDATE_VIBRATO;
    if (track->playingType != AKAO_MUSIC) {
        track->vibratoDelay = 0;
        depth = *track->akaoSequencePointer++;
        if (depth) {
            track->vibratoDepth = depth << 8;
        }
    } else {
        track->vibratoDelay = *track->akaoSequencePointer++;
    }
    rate = *track->akaoSequencePointer++;
    track->vibratoRate = rate;
    if (rate == 0) {
        track->vibratoRate = 256;
    }
    pitch = track->basePitch & 0xFFFF;
    track->vibratoType = *track->akaoSequencePointer++;
    amplitude = (track->vibratoDepth & 0x7F00) >> 8;
    if (track->vibratoDepth & 0x8000) {
        base = (amplitude * pitch) >> 7;
    } else {
        base = (amplitude * ((pitch * 15) >> 8)) >> 7;
    }
    track->vibratoBase = base;
    track->vibratoWave = g_AkaoWaveTableKey[track->vibratoType];
    track->vibratoDelayCur = track->vibratoDelay;
    track->vibratoRateCur = 1;
}

void AkaoOp_B5_VibratoDepth(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 pitch;
    u16 depth;
    u32 amplitude;
    s32 base;

    depth = *track->akaoSequencePointer++ << 8;
    pitch = track->basePitch;
    track->vibratoDepth = depth;
    amplitude = (depth & 0x7F00) >> 8;
    if (depth & 0x8000) {
        base = amplitude * pitch;
    } else {
        base = amplitude * ((pitch * 15) >> 8);
    }
    track->vibratoBase = base >> 7;
}

void AkaoOp_DD_VibratoDepthSlide(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u16 steps;
    u8* addr;

    addr = track->akaoSequencePointer;
    track->akaoSequencePointer = addr + 1;
    steps = addr[0];
    if (steps == 0) {
        steps = 256;
    }
    track->akaoSequencePointer = addr + 2;
    track->vibratoDepthSlideStep = ((addr[1] << 8) - track->vibratoDepth) / steps;
    track->vibratoDepthSlideSteps = steps;
}

static void AkaoOp_B6_VibratoOff(AkaoChannel* track) {
    track->vibratoPitch = 0;
    track->updateFlags &= ~AKAO_UPDATE_VIBRATO;
    track->voiceAttr.mask |= SPU_VOICE_PITCH;
}

void AkaoOp_B8_Tremolo(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u8 depth;
    u8 rate;

    track->updateFlags |= AKAO_UPDATE_TREMOLO;
    if (track->playingType != AKAO_MUSIC) {
        track->tremoloDelay = 0;
        depth = *track->akaoSequencePointer++;
        if (depth) {
            track->tremoloDepth = depth << 8;
        }
    } else {
        track->tremoloDelay = *track->akaoSequencePointer++;
    }
    rate = *track->akaoSequencePointer++;
    track->tremoloRate = rate;
    if (rate == 0) {
        track->tremoloRate = 256;
    }
    track->tremoloType = *track->akaoSequencePointer++;
    track->tremoloWave = g_AkaoWaveTableKey[track->tremoloType];
    track->tremoloDelayCur = track->tremoloDelay;
    track->tremoloRateCur = 1;
}

static void AkaoOp_B9_TremoloDepth(AkaoChannel* track) { track->tremoloDepth = *track->akaoSequencePointer++ << 8; }

static void AkaoOp_DE_TremoloDepthSlideFromCurr(AkaoChannel* track) {
    u16 steps;
    u8* addr;
    s32 delta;

    addr = track->akaoSequencePointer;
    track->akaoSequencePointer = addr + 1;
    steps = addr[0];
    if (steps == 0) {
        steps = 256;
    }
    track->akaoSequencePointer = addr + 2;
    delta = ((addr[1] << 8) - track->tremoloDepth) / steps;
    track->tremoloDepthSlideSteps = steps;
    track->tremoloDepthSlideStep = delta;
}

static void AkaoOp_BA_TremoloOff(AkaoChannel* track) {
    track->tremoloVol = 0;
    track->updateFlags &= ~AKAO_UPDATE_TREMOLO;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoOp_BC_SetPanLfo(AkaoChannel* track) {
    u8* addr;
    u8* addr2;
    u8 rate;

    addr = track->akaoSequencePointer;
    track->updateFlags |= AKAO_UPDATE_PAN_LFO;
    track->akaoSequencePointer = addr + 1;
    rate = *addr;
    track->panLfoRate = rate;
    if (rate == 0) {
        track->panLfoRate = 256;
    }
    addr2 = track->akaoSequencePointer;
    track->akaoSequencePointer = addr2 + 1;
    track->panLfoType = *addr2;
    track->panLfoWave = g_AkaoWaveTableKey[track->panLfoType];
    track->panLfoRateCur = 1;
}

static void AkaoOp_BD_PanLfoDepth(AkaoChannel* track) { track->panLfoDepth = *track->akaoSequencePointer++ << 7; }

static void AkaoOp_DF_PanLfoDepthSlideFromCurr(AkaoChannel* track) {
    u8* addr;
    s32 steps;
    s32 delta;

    addr = track->akaoSequencePointer;
    track->akaoSequencePointer = addr + 1;
    steps = *addr;
    if (steps == 0) {
        steps = 256;
    }
    track->akaoSequencePointer = addr + 2;
    delta = ((addr[1] << 7) - track->panLfoDepth) / steps;
    track->panLfoDepthSlideSteps = steps;
    track->panLfoDepthSlideStep = delta;
}

static void AkaoOp_BE_PanLfoOff(AkaoChannel* track) {
    track->panLfoVol = 0;
    track->updateFlags &= ~AKAO_UPDATE_PAN_LFO;
    track->voiceAttr.mask |= AKAO_UPDATE_SPU_VOICE;
}

static void AkaoOp_C4_NoiseOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->noiseMask |= mask;
    } else {
        g_AkaoSfxLanes->noiseMask |= mask;
    }
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
    AkaoUpdateNoiseVoices();
}

static void AkaoOp_C5_NoiseOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->noiseMask &= ~mask;
    } else {
        g_AkaoSfxLanes->noiseMask &= ~mask;
    }
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
    AkaoUpdateNoiseVoices();
    track->noiseSwitchDelay = 0;
}

static void AkaoOp_C6_PitchLfoOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->pitchLfoMask |= mask;
    } else if (!(mask & AKAO_VOICES_EVEN)) {
        g_AkaoSfxLanes->pitchLfoMask |= mask;
    }
    AkaoUpdatePitchLfoVoices();
}

static void AkaoOp_C7_PitchLfoOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->pitchLfoMask &= ~mask;
    } else {
        g_AkaoSfxLanes->pitchLfoMask &= ~mask;
    }
    AkaoUpdatePitchLfoVoices();
    track->pitchLfoSwitchDelay = 0;
}

static void AkaoOp_C2_ReverbOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->reverbMask |= mask;
    } else {
        g_AkaoSfxLanes->reverbMask |= mask;
    }
    AkaoUpdateReverbVoices();
}

static void AkaoOp_C3_ReverbOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    if (track->playingType == AKAO_MUSIC) {
        config->reverbMask &= ~mask;
    } else {
        g_AkaoSfxLanes->reverbMask &= ~mask;
    }
    AkaoUpdateReverbVoices();
}

static void AkaoOp_CC_LegatoOn(AkaoChannel* track) { track->sfxMask = AKAO_SFX_LEGATO; }

static void AkaoOp_CD_LegatoOff(void) {} // done by AkaoGetNextNote

static void AkaoOp_D0_FullLengthOn(AkaoChannel* track) { track->sfxMask = AKAO_SFX_FULL_LENGTH; }

static void AkaoOp_D1_FullLengthOff(void) {} // done by AkaoGetNextNote

void AkaoOp_AC_NoiseClockFreq(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u8 freq;

    freq = *track->akaoSequencePointer++;
    if (track->playingType == AKAO_MUSIC) {
        if (freq & 0xC0) {
            config->noiseClock = (config->noiseClock + (freq & 0x3F)) & 0x3F;
        } else {
            config->noiseClock = freq;
        }
    } else if (freq & 0xC0) {
        g_AkaoSfxLanes->noiseClock = (g_AkaoSfxLanes->noiseClock + (freq & 0x3F)) & 0x3F;
    } else {
        g_AkaoSfxLanes->noiseClock = freq;
    }
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
}

void AkaoOp_AD_SetAr(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.ar = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_AMODE | SPU_VOICE_ADSR_AR;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.ar = track->voiceAttr.ar;
    }
}

void AkaoOp_AE_SetDr(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.dr = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_DR;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.dr = track->voiceAttr.dr;
    }
}

void AkaoOp_AF_SetSl(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.sl = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_SL;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.sl = track->voiceAttr.sl;
    }
}

void AkaoOp_B1_SetSr(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.sr = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_SMODE | SPU_VOICE_ADSR_SR;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.sr = track->voiceAttr.sr;
    }
}

void AkaoOp_B2_SetRr(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.rr = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_RR;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.rr = track->voiceAttr.rr;
    }
}

void AkaoOp_B7_AttackMode(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.a_mode = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_AMODE;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.a_mode = track->voiceAttr.a_mode;
    }
}

void AkaoOp_BB_SustainMode(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.s_mode = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_SMODE;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.s_mode = track->voiceAttr.s_mode;
    }
}

void AkaoOp_BF_ReleaseMode(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->voiceAttr.r_mode = *track->akaoSequencePointer++;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_RMODE;
    if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
        g_Channels[track->overlayChannelId].voiceAttr.r_mode = track->voiceAttr.r_mode;
    }
}

void AkaoOp_F8_AltVoiceOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s32 used, i, bit;

    track->voiceAttr.rr = *track->akaoSequencePointer++;
    if (track->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
        return;
    }

    used = config->activeMask | config->overMask | config->altMask;
    for (i = 0, bit = 1; bit & AKAO_VOICES_ALL; i++, bit <<= 1) {
        if ((used & bit) == 0) {
            break;
        }
    }

    if (bit & AKAO_VOICES_ALL) {
        config->altMask |= bit;
        track->alternativeVoice = i & 0xFFFF;
        track->updateFlags |= AKAO_UPDATE_ALTERNATIVE;
    }
}

void AkaoOp_F9_AltVoiceOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    config->altMask &= ~(1 << track->alternativeVoice);
    track->updateFlags &= ~AKAO_UPDATE_ALTERNATIVE;
    track->voiceAttr.rr = g_AkaoInstrument[track->currentInstrument].rr;
    track->voiceAttr.mask |= SPU_VOICE_ADSR_RMODE | SPU_VOICE_ADSR_RR;
}

void AkaoOp_C8_LoopPoint(AkaoChannel* track) {
    track->loopId = (track->loopId + 1) & 3;
    track->loopPoint[track->loopId] = track->akaoSequencePointer;
    track->loopTimes[track->loopId] = 0;
}

void AkaoOp_C9_LoopReturnTimes(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u16 times;

    times = *track->akaoSequencePointer++;
    if (times == 0) {
        times = 256;
    }
    if (++track->loopTimes[track->loopId] != times) {
        track->akaoSequencePointer = track->loopPoint[track->loopId];
    } else {
        track->loopId = (track->loopId - 1) & 3;
    }
}

void AkaoOp_F0_LoopJumpTimes(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u16 times;

    times = *track->akaoSequencePointer++;
    if (times == 0) {
        times = 256;
    }
    if (track->loopTimes[track->loopId] + 1 != times) {
        track->akaoSequencePointer += 2;
    } else {
        track->akaoSequencePointer += READ_S16(track->akaoSequencePointer);
    }
}

void AkaoOp_F1_LoopBreakTimes(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    u16 times;

    times = *track->akaoSequencePointer++;
    if (times == 0) {
        times = 256;
    }
    if (track->loopTimes[track->loopId] + 1 != times) {
        track->akaoSequencePointer += 2;
    } else {
        track->akaoSequencePointer += READ_S16(track->akaoSequencePointer);
        track->loopId = (track->loopId - 1) & 3;
    }
}

void AkaoOp_CA_LoopReturn(AkaoChannel* track) {
    track->loopTimes[track->loopId]++;
    track->akaoSequencePointer = track->loopPoint[track->loopId];
}

static void AkaoOp_A2_NextNoteLength(AkaoChannel* track) {
    u16 length = *track->akaoSequencePointer++;

    track->lengthFixed = 0;
    track->length = AKAO_LENGTH(length, length);
    track->lengthStored = length;
}

static void AkaoOp_DC_FixNoteLength(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    short delta = READ_S8(track->akaoSequencePointer);
    if (delta) {
        delta += track->lengthStored;
        if (delta < 1) {
            delta = 1;
        } else if (delta > 255) {
            delta = 255;
        }
    }
    track->lengthFixed = delta;
}

static void AkaoOp_EC_DrumModeOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->drumKeys = (AkaoDrumKey*)(track->akaoSequencePointer + READ_S16(track->akaoSequencePointer));
    track->updateFlags |= AKAO_UPDATE_DRUM_MODE;
}

static void AkaoOp_ED_DrumModeOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags &= ~AKAO_UPDATE_DRUM_MODE;
}

static void AkaoOp_FD_TimeSignature(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    config->ticksPerBeat = *track->akaoSequencePointer++;
    config->beatsPerMeasure = *track->akaoSequencePointer++;
    config->tickCur = 0;
    config->beatCur = 0;
}

static void AkaoOp_FE_MeasureNumber(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    config->measureNumber = *track->akaoSequencePointer++;
    config->measureNumber |= *track->akaoSequencePointer++ << 8;
}

static void AkaoOp_F3_PauseMusic(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) { config->pauseMusic = 1; }

static void AkaoOp_B0_SetVoiceDrSl(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoOp_AE_SetDr(track, config, mask);
    AkaoOp_AF_SetSl(track, config, mask);
}

static void AkaoOp_CE_NoiseSwitch(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    int delay = *track->akaoSequencePointer++;
    if (delay == 0) {
        track->noiseSwitchDelay = 257;
    } else {
        track->noiseSwitchDelay = delay + 1;
    }
    AkaoOp_C4_NoiseOn(track, config, mask);
}

static void AkaoOp_CF_NoiseToggleDelayed(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s16 delay = *track->akaoSequencePointer++;
    if (delay == 0) {
        delay = 257;
    } else {
        delay++;
    }
    track->noiseSwitchDelay = delay;
}

static void AkaoOp_D2_PitchLfoSwitch(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    int delay = *track->akaoSequencePointer++;
    if (delay == 0) {
        track->pitchLfoSwitchDelay = 257;
    } else {
        track->pitchLfoSwitchDelay = delay + 1;
    }
    AkaoOp_C6_PitchLfoOn(track, config, mask);
}

static void AkaoOp_D3_PitchLfoToggleDelayed(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    s16 delay = *track->akaoSequencePointer++;
    if (delay == 0) {
        delay = 257;
    } else {
        delay++;
    }
    track->pitchLfoSwitchDelay = delay;
}

static void AkaoOp_CB_SfxReset(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags &= ~AKAO_UPDATE_LFO_MASK;
    AkaoOp_C5_NoiseOff(track, config, mask);
    AkaoOp_C7_PitchLfoOff(track, config, mask);
    AkaoOp_C3_ReverbOff(track, config, mask);
    track->sfxMask &= ~(AKAO_SFX_LEGATO | AKAO_SFX_FULL_LENGTH);
}

static void AkaoOp_D4_SideChainPitchOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags |= AKAO_UPDATE_SIDE_CHAIN_PITCH;
}

static void AkaoOp_D5_SideChainPitchOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags &= ~AKAO_UPDATE_SIDE_CHAIN_PITCH;
}

static void AkaoOp_D6_SideChainVolOn(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags |= AKAO_UPDATE_SIDE_CHAIN_VOL;
}

static void AkaoOp_D7_SideChainVolOff(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->updateFlags &= ~AKAO_UPDATE_SIDE_CHAIN_VOL;
}

static void AkaoOp_EE_Jump(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    track->akaoSequencePointer += READ_S16(track->akaoSequencePointer);
}

static void AkaoOp_EF_JumpConditional(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    int cond = *track->akaoSequencePointer++;
    if (config->condition != 0 && cond <= config->condition) {
        track->akaoSequencePointer += READ_S16(track->akaoSequencePointer);
        config->conditionStored = cond;
    } else {
        track->akaoSequencePointer += 2;
    }
}

void AkaoOp_A0_FinishChannel(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoChannel* channel;
    u32 keep;
    u16 id;

    if (track->playingType == AKAO_MUSIC) {
        keep = mask ^ AKAO_VOICES_ALL;
        config->activeMask &= keep;
        if (config->activeMask == 0) {
            config->musicId = BGM_NONE;
        }
        config->noiseMask &= keep;
        config->reverbMask &= keep;
        config->pitchLfoMask &= keep;
        if (track->updateFlags & AKAO_UPDATE_OVERLAY) {
            id = track->overlayChannelId;
            if (g_AkaoMusicSlot) {
                id -= AKAO_NUM_VOICES;
            }
            config->overMask &= ~(1 << id);
        }
        if (track->updateFlags & AKAO_UPDATE_ALTERNATIVE) {
            config->altMask &= ~(1 << track->alternativeVoice);
        }
    } else {
        keep = mask ^ AKAO_VOICES_SFX;
        g_AkaoSfxLanes[0].activeMask &= keep;
        g_AkaoSfxLanes->noiseMask &= keep;
        g_AkaoSfxLanes->reverbMask &= keep;
        g_AkaoSfxLanes->pitchLfoMask &= keep;
        // The music gets the voice back, silent until its next note.
        g_AkaoBgmLanes->onMask &= ~mask;
        g_AkaoBgmLanes->keyedMask &= ~mask;
        g_AkaoBgmLanes->offMask &= ~mask;
        channel = &g_Channels[track->alternativeVoice];
        channel->voiceAttr.mask |= AKAO_UPDATE_SPU_BASE;
    }
    track->updateFlags = 0;
    g_AkaoBgmLanes->updateFlags |= AKAO_UPDATE_NOISE_CLOCK;
    AkaoUpdateNoiseVoices();
    AkaoUpdateReverbVoices();
    AkaoUpdatePitchLfoVoices();
}

// Unused opcodes end the channel.
static void AkaoOp_Null(AkaoChannel* track, AkaoChannelConfig* config, u32 mask) {
    AkaoOp_A0_FinishChannel(track, config, mask);
}

// Commands use the full byte as an index. Sequence handlers start at opcode 0xA0.
AkaoCommandHandler g_AkaoCommandHandler[0x100] = {
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_10_PlayMusic, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_14_PlayMusicSaveCurrent,
    AkaoCmd_15_PlayMusicSwapSaved, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_18_FadePlayMusic,
    AkaoCmd_19_FadePlayMusicSaveCurrent, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_20_PlaySound, AkaoCmd_21_PlayTwoSounds, AkaoCmd_22_PlayThreeSounds,
    AkaoCmd_23_PlayFourSounds, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_20_PlaySound,
    AkaoCmd_29_PlaySlot1, AkaoCmd_2A_PlaySlot0, AkaoCmd_2B_PlaySlot3, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_30_PlayMenuSound, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_34_PlayDirect,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_80_SetStereoMode, AkaoCmd_81_SetMonoMode,
    AkaoCmd_82_SetStereoChannels, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_90_SetMuteMusicMask, AkaoCmd_Null, AkaoCmd_92_SetCondition, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_9A_ResumeMusic,
    AkaoCmd_9B_PauseMusic, AkaoCmd_9C_ResumeSfx, AkaoCmd_9D_PauseSfx,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_A0_SetVolBalanceSlot2, AkaoCmd_A1_SetVolBalanceSlot1,
    AkaoCmd_A2_SetVolBalanceSlot0, AkaoCmd_A3_SetVolBalanceSlot3, AkaoCmd_A4_SlideVolBalanceSlot2,
    AkaoCmd_A5_SlideVolBalanceSlot1, AkaoCmd_A6_SlideVolBalanceSlot0, AkaoCmd_A7_SlideVolBalanceSlot3,
    AkaoCmd_A8_SetPanSlot2, AkaoCmd_A9_SetPanSlot1, AkaoCmd_AA_SetPanSlot0, AkaoCmd_AB_SetPanSlot3,
    AkaoCmd_AC_SlidePanSlot2, AkaoCmd_AD_SlidePanSlot1, AkaoCmd_AE_SlidePanSlot0, AkaoCmd_AF_SlidePanSlot3,
    AkaoCmd_B0_SetPitchSlot2, AkaoCmd_B1_SetPitchSlot1, AkaoCmd_B2_SetPitchSlot0, AkaoCmd_B3_SetPitchSlot3,
    AkaoCmd_B4_SlidePitchSlot2, AkaoCmd_B5_SlidePitchSlot1, AkaoCmd_B6_SlidePitchSlot0, AkaoCmd_B7_SlidePitchSlot3,
    AkaoCmd_B8_SetAllVolBalance, AkaoCmd_B9_SlideAllVolBalance, AkaoCmd_BA_SetAllPan, AkaoCmd_BB_SlideAllPan,
    AkaoCmd_BC_SetAllPitch, AkaoCmd_BD_SlideAllPitch, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_C0_VolumeSet,
    AkaoCmd_C1_VolSlideFromCurr, AkaoCmd_C2_VolSlideBetweenTargets, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_C8_SetCdVol, AkaoCmd_C9_CdVolSlideFromCurr,
    AkaoCmd_CA_CdVolSlideBetweenTargets, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_D0_SetTempo, AkaoCmd_D1_TempoSlideFromCurr, AkaoCmd_D2_TempoSlideBetweenTargets, AkaoCmd_Null,
    AkaoCmd_D4_SetPitch, AkaoCmd_D5_PitchSlideFromCurr, AkaoCmd_D6_PitchSlideBetweenTargets, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_E0_SetReverbPan, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_E4_SetReverbMul, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_F0_StopMusic, AkaoCmd_F1_StopAllSounds, AkaoCmd_F2_ClearSavedMusic0,
    AkaoCmd_F3_ClearSavedMusic1, AkaoCmd_F4_SaveState, AkaoCmd_F5_RestoreState, AkaoCmd_Null, AkaoCmd_Null,
    AkaoCmd_F8_PlayStream, AkaoCmd_F9_PlayStreamReverb, AkaoCmd_FA_StopStream, AkaoCmd_Null,
    AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null, AkaoCmd_Null,
};
// Bytes of the opcodes 0xA0..0xFF, the opcode itself included; 0 where AkaoGetNextNote has a case or ends the channel.
u8 g_AkaoOpcodeLength[0x60] = {
    0, 2, 2, 2, 3, 2, 1, 1, 2, 3, 2, 3, 2, 2, 2, 2, 3, 2, 2, 1, 4, 2, 1, 2, 4, 2, 1, 2, 3, 2, 1, 2, 2, 2, 1, 1, 1, 1,
    1, 1, 1, 0, 0, 0, 1, 0, 2, 2, 1, 0, 2, 2, 1, 1, 1, 1, 2, 2, 2, 0, 2, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 3, 4, 3, 4,
    3, 1, 0, 0, 0, 0, 2, 1, 3, 1, 2, 3, 2, 1, 0, 0, 0, 3, 3, 0,
};
// Bytes of a note or opcode; 0 where AkaoScanSequenceTerminator stops, which includes all opcodes from 0xE0.
u8 g_AkaoOpcodeSize[0x100] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 3, 2, 1, 1, 2, 3, 2, 3, 2, 2, 2, 2, 3, 2, 2, 1, 4, 2, 1, 2, 4, 2, 1, 2, 3, 2,
    1, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 2, 0, 1, 1, 1, 2, 2, 1, 1, 2, 2, 1, 1, 1, 1, 2, 2, 2, 1, 2, 3, 3, 3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
void (*g_AkaoOpcodeHandler[96])() = {
    AkaoOp_A0_FinishChannel, AkaoOp_A1_LoadInstrument, AkaoOp_A2_NextNoteLength, AkaoOp_A3_MasterVol,
    AkaoOp_A4_PitchBendSlide, AkaoOp_A5_SetOctave, AkaoOp_A6_IncOctave, AkaoOp_A7_DecOctave, AkaoOp_A8_SetVol,
    AkaoOp_A9_SetVolSlide, AkaoOp_AA_SetPan, AkaoOp_AB_SetPanSlide, AkaoOp_AC_NoiseClockFreq, AkaoOp_AD_SetAr,
    AkaoOp_AE_SetDr, AkaoOp_AF_SetSl, AkaoOp_B0_SetVoiceDrSl, AkaoOp_B1_SetSr, AkaoOp_B2_SetRr, AkaoOp_B3_ResetAdsr,
    AkaoOp_B4_Vibrato, AkaoOp_B5_VibratoDepth, AkaoOp_B6_VibratoOff, AkaoOp_B7_AttackMode, AkaoOp_B8_Tremolo,
    AkaoOp_B9_TremoloDepth, AkaoOp_BA_TremoloOff, AkaoOp_BB_SustainMode, AkaoOp_BC_SetPanLfo, AkaoOp_BD_PanLfoDepth,
    AkaoOp_BE_PanLfoOff, AkaoOp_BF_ReleaseMode, AkaoOp_C0_TransposeAbsolute, AkaoOp_C1_TransposeRelative,
    AkaoOp_C2_ReverbOn, AkaoOp_C3_ReverbOff, AkaoOp_C4_NoiseOn, AkaoOp_C5_NoiseOff, AkaoOp_C6_PitchLfoOn,
    AkaoOp_C7_PitchLfoOff, AkaoOp_C8_LoopPoint, AkaoOp_C9_LoopReturnTimes, AkaoOp_CA_LoopReturn, AkaoOp_CB_SfxReset,
    AkaoOp_CC_LegatoOn, AkaoOp_CD_LegatoOff, AkaoOp_CE_NoiseSwitch, AkaoOp_CF_NoiseToggleDelayed,
    AkaoOp_D0_FullLengthOn, AkaoOp_D1_FullLengthOff, AkaoOp_D2_PitchLfoSwitch,
    AkaoOp_D3_PitchLfoToggleDelayed,
    AkaoOp_D4_SideChainPitchOn, AkaoOp_D5_SideChainPitchOff, AkaoOp_D6_SideChainVolOn,
    AkaoOp_D7_SideChainVolOff, AkaoOp_D8_FineTuningAbsolute, AkaoOp_D9_FineTuningRelative,
    AkaoOp_DA_PortamentoOn, AkaoOp_DB_PortamentoOff, AkaoOp_DC_FixNoteLength, AkaoOp_DD_VibratoDepthSlide,
    AkaoOp_DE_TremoloDepthSlideFromCurr, AkaoOp_DF_PanLfoDepthSlideFromCurr, AkaoOp_Null, AkaoOp_Null, AkaoOp_Null,
    AkaoOp_Null, AkaoOp_Null, AkaoOp_Null, AkaoOp_Null, AkaoOp_Null, AkaoOp_E8_Tempo, AkaoOp_E9_TempoSlide,
    AkaoOp_EA_ReverbDepth, AkaoOp_EB_ReverbDepthSlide, AkaoOp_EC_DrumModeOn, AkaoOp_ED_DrumModeOff, AkaoOp_EE_Jump,
    AkaoOp_EF_JumpConditional, AkaoOp_F0_LoopJumpTimes, AkaoOp_F1_LoopBreakTimes, AkaoOp_F2_LoadInstrumentLoop,
    AkaoOp_F3_PauseMusic, AkaoOp_F4_OverlayVoiceOn, AkaoOp_F5_OverlayVoiceOff, AkaoOp_F6_OverlayVolBalance,
    AkaoOp_F7_OverlayVolBalanceSlide, AkaoOp_F8_AltVoiceOn, AkaoOp_F9_AltVoiceOff, AkaoOp_Null, AkaoOp_Null,
    AkaoOp_Null, AkaoOp_FD_TimeSignature, AkaoOp_FE_MeasureNumber, AkaoOp_Null,
};
u16 g_AkaoLengthTable[11] = {
    AKAO_LENGTH(192, 192), AKAO_LENGTH(96, 96), AKAO_LENGTH(48, 48), AKAO_LENGTH(24, 24),
    AKAO_LENGTH(12, 12),   AKAO_LENGTH(6, 6),   AKAO_LENGTH(3, 3),   AKAO_LENGTH(32, 32),
    AKAO_LENGTH(16, 16),   AKAO_LENGTH(8, 8),   AKAO_LENGTH(4, 4),
};
u8 g_AkaoDummyStopSequence[] = {AKAO_OP_FINISH_CHANNEL, 0, 0, 0};
// Volume of each side by pan. The second half is for a pan that the LFO takes over either edge.
s16 g_AkaoLeftVolumeTable[0x100] = {
    32640, 32384, 32128, 31872, 31616, 31360, 31104, 30848, 30592, 30336, 30080, 29824, 29568, 29312, 29056, 28800,
    28544, 28288, 28032, 27776, 27520, 27264, 27008, 26752, 26496, 26240, 25984, 25728, 25472, 25216, 24960, 24704,
    24448, 24192, 23936, 23680, 23424, 23168, 22912, 22656, 22400, 22144, 21888, 21632, 21376, 21120, 20864, 20608,
    20352, 20096, 19840, 19584, 19328, 19072, 18816, 18560, 18304, 18048, 17792, 17536, 17280, 17024, 16768, 16512,
    16256, 16000, 15744, 15488, 15232, 14976, 14720, 14464, 14208, 13952, 13696, 13440, 13184, 12928, 12672, 12416,
    12160, 11904, 11648, 11392, 11136, 10880, 10624, 10368, 10112, 9856, 9600, 9344, 9088, 8832, 8576, 8320, 8064,
    7808, 7552, 7296, 7040, 6784, 6528, 6272, 6016, 5760, 5504, 5248, 4992, 4736, 4480, 4224, 3968, 3712, 3456, 3200,
    2944, 2688, 2432, 2176, 1920, 1664, 1408, 1152, 896, 640, 384, 128, 0, -1, -4, -9, -16, -25, -36, -49, -64, -81,
    -100, -121, -144, -169, -196, -225, -256, -289, -324, -361, -400, -441, -484, -529, -576, -625, -676, -729, -784,
    -841, -900, -961, -1024, -1089, -1156, -1225, -1296, -1369, -1444, -1521, -1600, -1681, -1764, -1849, -1936,
    -2025, -2116, -2209, -2304, -2401, -2500, -2601, -2704, -2809, -2916, -3025, -3136, -3249, -3364, -3481, -3600,
    -3721, -3844, -3969, 4096, 4225, 4356, 4489, 4624, 4761, 4900, 5041, 5184, 5329, 5476, 5625, 5776, 5929, 6084,
    6241, 6400, 6561, 6724, 6889, 7056, 7225, 7396, 7569, 7744, 7921, 8100, 8281, 8464, 8649, 8836, 9025, 9216, 9409,
    9604, 9801, 10000, 10201, 10404, 10609, 10816, 11025, 11236, 11449, 11664, 11881, 12100, 12321, 12544, 12769,
    12996, 13225, 13456, 13689, 13924, 14161, 14400, 14641, 14884, 15129, 15376, 15625, 15876, 16129,
};
//! @bug 5084 and -1981 should be 5041 and -1681, the squares of 71 and 41, as on the left
s16 g_AkaoRightVolumeTable[0x100] = {
    128, 384, 640, 896, 1152, 1408, 1664, 1920, 2176, 2432, 2688, 2944, 3200, 3456, 3712, 3968, 4224, 4480, 4736,
    4992, 5248, 5504, 5760, 6016, 6272, 6528, 6784, 7040, 7296, 7552, 7808, 8064, 8320, 8576, 8832, 9088, 9344, 9600,
    9856, 10112, 10368, 10624, 10880, 11136, 11392, 11648, 11904, 12160, 12416, 12672, 12928, 13184, 13440, 13696,
    13952, 14208, 14464, 14720, 14976, 15232, 15488, 15744, 16000, 16256, 16512, 16768, 17024, 17280, 17536, 17792,
    18048, 18304, 18560, 18816, 19072, 19328, 19584, 19840, 20096, 20352, 20608, 20864, 21120, 21376, 21632, 21888,
    22144, 22400, 22656, 22912, 23168, 23424, 23680, 23936, 24192, 24448, 24704, 24960, 25216, 25472, 25728, 25984,
    26240, 26496, 26752, 27008, 27264, 27520, 27776, 28032, 28288, 28544, 28800, 29056, 29312, 29568, 29824, 30080,
    30336, 30592, 30848, 31104, 31360, 31616, 31872, 32128, 32384, 32640, 16129, 15876, 15625, 15376, 15129, 14884,
    14641, 14400, 14161, 13924, 13689, 13456, 13225, 12996, 12769, 12544, 12321, 12100, 11881, 11664, 11449, 11236,
    11025, 10816, 10609, 10404, 10201, 10000, 9801, 9604, 9409, 9216, 9025, 8836, 8649, 8464, 8281, 8100, 7921, 7744,
    7569, 7396, 7225, 7056, 6889, 6724, 6561, 6400, 6241, 6084, 5929, 5776, 5625, 5476, 5329, 5184, 5084, 4900, 4761,
    4624, 4489, 4356, 4225, 4096, -3969, -3844, -3721, -3600, -3481, -3364, -3249, -3136, -3025, -2916, -2809, -2704,
    -2601, -2500, -2401, -2304, -2209, -2116, -2025, -1936, -1849, -1764, -1981, -1600, -1521, -1444, -1369, -1296,
    -1225, -1156, -1089, -1024, -961, -900, -841, -784, -729, -676, -625, -576, -529, -484, -441, -400, -361, -324,
    -289, -256, -225, -196, -169, -144, -121, -100, -81, -64, -49, -36, -25, -16, -9, -4, -1, 0,
};
#include "akao_waves.inc"
s16* g_AkaoWaveTableKey[0x10] = {
    s_LfoWaveSquareFadeIn,
    s_LfoWaveSquare,
    s_LfoWaveSquareUpFadeIn,
    s_LfoWaveSquareUp,
    s_LfoWaveSquareDownFadeIn,
    s_LfoWaveSquareDown,
    s_LfoWaveSineFadeIn,
    s_LfoWaveSine,
    s_LfoWaveTriangleFadeIn,
    s_LfoWaveTriangle,
    s_LfoWaveFastSineFadeIn,
    s_LfoWaveFastSine,
    s_LfoWaveRandom,
    s_LfoWaveTriangle,
    s_LfoWaveTriangleFadeIn,
    s_LfoWaveTriangle,
};
u8 g_AkaoDefaultSound[0x20] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 12, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
u32 g_AkaoStreamWork[] = {0x80138250, 1}; // unused in the original

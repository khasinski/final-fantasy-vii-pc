//! PSYQ=3.3 CC1=2.6.3 G=8 COMM=true

#include "main/akao_private.h"
#include <kernel.h>
#include <libapi.h>
#include <libetc.h>

u32 g_AkaoSoundEvent = 0;
s32 g_AkaoUpdateTimeTotal = 0;   // of the last four calls of AkaoMain, never read
volatile s16 g_AkaoTransfer = 0; // an SPU transfer is running
u16 g_AkaoSlideTick = 0;         // AkaoUpdateGlobalSlides works on every fourth update
s32 g_AkaoInitFlag = 0;          // unused

s32 g_AkaoStreamMask;
s16 g_AkaoPitchMulMusicSlideSteps;
s16 g_AkaoVolMulMusicSlideSteps;
s16 g_AkaoTempoMulMusicSlideSteps;
s32 g_AkaoVolMulMusic;
u16 g_AkaoReverbPan;
u16* g_AkaoEffectsAll;
u8* g_AkaoEffectsAllSeq;
s32 g_AkaoMutex;
u16 g_AkaoReverbMul;
u16 g_AkaoCdVolSlideSteps;
AkaoCdVol g_AkaoCdVol;
u32 g_AkaoMuteMusicMask;
s32 g_AkaoPitchMulMusic;
s32 g_AkaoTempoMulMusic;
s32 g_AkaoControlFlags;
s32 g_AkaoCommandQueueCount;
s32 g_Channel2VoiceMask;
u16 g_AkaoLastHcount;

void AkaoSpuTransferComplete(void) {
    SpuSetTransferCallback(NULL);
    g_AkaoTransfer = 0;
}

void AkaoSpuTransferPrep(void) {
    g_AkaoTransfer = 1;
    SpuSetTransferCallback(AkaoSpuTransferComplete);
}

static void AkaoSpuWrite(u8* addr, s32 size) {
    AkaoSpuTransferPrep();
    SpuWrite(addr, size);
}

// Unused in the original.
static void AkaoSpuRead(u8* addr, s32 size) {
    AkaoSpuTransferPrep();
    SpuRead(addr, size);
}

void AkaoSpuTransferSync(void) {
    while (g_AkaoTransfer != 0) {
    }
}

void AkaoInitData(void) {
    AkaoCrossfade* work;
    AkaoChannel* channel;
    u16 i;

    g_AkaoBgmLanes[0].stereoMono = AKAO_STEREO;
    g_AkaoVolMulMusic = AKAO_VOL_MAX << 16;
    g_AkaoCdVol.value = 0x7FFF0000;
    g_AkaoPrevBgmLanes[1].musicId = BGM_NONE;
    g_AkaoPrevBgmLanes[0].musicId = BGM_NONE;
    g_AkaoBgmLanes[1].musicId = BGM_NONE;
    g_AkaoBgmLanes[0].musicId = BGM_NONE;
    g_AkaoPrevBgmLanes[1].activeMask = 0;
    g_AkaoPrevBgmLanes[0].activeMask = 0;
    g_AkaoSfxLanes->activeMask = 0;
    g_AkaoBgmLanes[1].activeMask = 0;
    g_AkaoBgmLanes[0].activeMask = 0;
    g_Channel2VoiceMask = 0;
    g_AkaoStreamMask = 0;
    g_AkaoSfxLanes->activeMaskStored = 0;
    g_AkaoBgmLanes[0].activeMaskStored = 0;
    g_AkaoCdVolSlideSteps = 0;
    g_AkaoVolMulMusicSlideSteps = 0;
    g_AkaoPitchMulMusicSlideSteps = 0;
    g_AkaoPitchMulMusic = 0;
    g_AkaoTempoMulMusicSlideSteps = 0;
    g_AkaoTempoMulMusic = 0;
    g_AkaoSfxLanes->pitchLfoMask = 0;
    g_AkaoBgmLanes[0].pitchLfoMask = 0;
    g_AkaoSfxLanes->reverbMask = 0;
    g_AkaoBgmLanes[0].reverbMask = 0;
    g_AkaoSfxLanes->noiseMask = 0;
    g_AkaoBgmLanes[0].noiseMask = 0;
    g_AkaoCommandQueue->opcode = 0;
    g_AkaoBgmLanes[0].ticksPerBeat = 0;
    g_AkaoBgmLanes[0].beatCur = 0;
    g_AkaoBgmLanes[0].beatsPerMeasure = 0;
    g_AkaoBgmLanes[0].measureNumber = 0;
    g_AkaoBgmLanes[0].reverbDepthSlideSteps = 0;
    g_AkaoBgmLanes->reverbDepth = 0;
    g_AkaoBgmLanes->reverbMode = 0;
    g_SpuCommonAttr.mask = SPU_COMMON_MVOLL | SPU_COMMON_MVOLR | SPU_COMMON_MVOLMODEL | SPU_COMMON_MVOLMODER |
                           SPU_COMMON_CDVOLL | SPU_COMMON_CDVOLR | SPU_COMMON_CDREV | SPU_COMMON_CDMIX |
                           SPU_COMMON_EXTVOLL | SPU_COMMON_EXTVOLR | SPU_COMMON_EXTREV | SPU_COMMON_EXTMIX;
    g_SpuCommonAttr.mvol.right = 0x3FFF;
    g_SpuCommonAttr.mvol.left = 0x3FFF;
    g_SpuCommonAttr.mvolmode.left = 0;
    g_SpuCommonAttr.mvolmode.right = 0;
    g_SpuCommonAttr.cd.volume.right = 0x7FFF;
    g_SpuCommonAttr.cd.volume.left = 0x7FFF;
    g_SpuCommonAttr.cd.reverb = SPU_OFF;
    g_SpuCommonAttr.cd.mix = SPU_ON;
    g_SpuCommonAttr.ext.volume.right = 0;
    g_SpuCommonAttr.ext.volume.left = 0;
    g_SpuCommonAttr.ext.reverb = SPU_OFF;
    g_SpuCommonAttr.ext.mix = SPU_OFF;
    SpuSetCommonAttr(&g_SpuCommonAttr);
    g_AkaoReverbMul = 0;
    g_AkaoLastHcount = 0;
    g_AkaoMutex = 0;
    g_AkaoCommandQueueCount = 0;
    g_AkaoMuteMusicMask = 0;
    g_Channel2VoiceMask = 0;
    g_AkaoControlFlags = 0;
    g_AkaoReverbPan = AKAO_PAN_CENTER;
    work = g_AkaoCrossfade;
    channel = g_Channels;
    for (i = 0; i < AKAO_NUM_VOICES; i++, channel++, work++) {
        work->steps = 0;
        work->volumeStep = 0;
        channel->sfxTicks = 0;
        channel->updateFlags = 0;
        channel->voiceAttr.voice_id = i;
        channel->playingType = AKAO_MUSIC;
        SpuSetVoiceVolumeAttr(i, 0, 0, 0, 0);
        work->volume = AKAO_VOL_MAX << 16;
    }
    channel = &g_Channels[AKAO_SFX_SLOT_0];
    for (i = AKAO_FIRST_SFX_VOICE; i < AKAO_NUM_VOICES; i++, channel++) {
        channel->pitchMulSoundSlideSteps = 0;
        channel->pitchMulSound = 0;
        channel->volBalanceSlideSteps = 0;
        channel->sfxTicks = 0;
        channel->updateFlags = 0;
        channel->alternativeVoice = i;
        channel->voiceAttr.voice_id = i;
        channel->playingType = AKAO_SOUND;
        channel->volBalance = AKAO_VOL_MAX << 8;
    }
    g_AkaoSfxLanes->tempoUpdate = 1;
    g_AkaoSfxLanes->offMask = 0;
    g_AkaoSfxLanes->keyedMask = 0;
    g_AkaoSfxLanes->onMask = 0;
    g_AkaoBgmLanes[0].offMask = 0;
    g_AkaoBgmLanes[0].keyedMask = 0;
    g_AkaoBgmLanes[0].onMask = 0;
    g_AkaoSfxLanes->tempo = 0x66A80000;
}

// Uploads the samples of an INSTR*.ALL file to the SPU and copies the instrument table of the matching INSTR*.DAT file.
void AkaoLoadInstr(u32* instrAll, u32* instrDat) {
    u32* dst;
    u32 count;
    SpuSetTransferStartAddr(*instrAll++);
    count = *instrAll++;
    instrAll += 2;
    AkaoSpuWrite((u8*)instrAll, count);
    dst = (u32*)&g_AkaoInstrument[0];
    count = sizeof(g_AkaoInstrument) / sizeof(u32);
    do {
        count--;
        *dst++ = *instrDat++;
    } while (count);
    AkaoSpuTransferSync();
}

// Same as AkaoLoadInstr, but only replaces the instruments from AKAO_INSTR2_FIRST onwards.
void AkaoLoadInstr2(u32* instrAll, u32* instrDat) {
    u32* dst;
    u32 count;
    SpuSetTransferStartAddr(*instrAll++);
    count = *instrAll++;
    instrAll += 2;
    AkaoSpuWrite((u8*)instrAll, count);
    dst = (u32*)&g_AkaoInstrument[AKAO_INSTR2_FIRST];
    count = (AKAO_INSTR_COUNT - AKAO_INSTR2_FIRST) * sizeof(AkaoInstrument) / sizeof(u32);
    do {
        count--;
        *dst++ = *instrDat++;
    } while (count);
    AkaoSpuTransferSync();
}

void AkaoStart(u32* instrAll, u32* instrDat) {
    g_AkaoEffectsAll = (u16*)g_AkaoEffectsBuffer;
    g_AkaoEffectsAllSeq = g_AkaoEffectsBuffer + AKAO_EFFECTS_SEQ;
    SpuInitMalloc(4, g_AkaoSpuMallocRec);
    SpuMallocWithStartAddr(AKAO_SPU_STREAM, AKAO_STREAM_BLOCK * 2);
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    AkaoLoadInstr(instrAll, instrDat);
    SpuSetTransferStartAddr(AKAO_SPU_DEFAULT_SOUND);
    AkaoSpuWrite(g_AkaoDefaultSound, sizeof(g_AkaoDefaultSound));
    AkaoSpuTransferSync();
    AkaoInitData();
    do {
        g_AkaoSoundEvent = OpenEvent(RCntCNT2, EvSpINT, EvMdINTR, (long (*)())AkaoMain);
    } while (g_AkaoSoundEvent == -1);
    while (EnableEvent(g_AkaoSoundEvent) == 0) {
    }
    while (SetRCnt(RCntCNT2, AKAO_TIMER_TARGET, RCntMdINTR) == 0) {
    }
    while (StartRCnt(RCntCNT2) == 0) {
    }
}

void AkaoLoadEffect(u32* effectAll) {
    u32* dst;
    u16 i;

    dst = (u32*)g_AkaoEffectsAll;
    i = sizeof(g_AkaoEffectsBuffer) / 4;
    do {
        i--;
        *dst++ = *effectAll++;
    } while (i != 0);
}

void AkaoDeinit(void) {
    while (StopRCnt(RCntCNT2) == 0) {
    }
    UnDeliverEvent(RCntCNT2, EvSpINT);
    while (DisableEvent(g_AkaoSoundEvent) == 0) {
    }
    while (CloseEvent(g_AkaoSoundEvent) == 0) {
    }
    SpuSetTransferCallback(NULL);
    SpuSetIRQ(SPU_OFF);
    SpuSetIRQCallback(NULL);
    SpuSetKey(SPU_OFF, AKAO_VOICES_ALL);
}

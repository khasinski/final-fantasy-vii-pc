//! PSYQ=3.3 COMM=true

#include <game.h>
#include <savevars.h>
#include <libcd.h>
#include <libetc.h>

#include <host/overlay.h>
#include <host/disc.h>
#include "main/cd.h"
#include "main/sysmenu.h"

#ifndef DISK_NUMBER_FILE
#define DISK_NUMBER_FILE "\\MINT\\DISKINFO.CNF;1"
#endif

#define CD_MAX_RETRIES 16 // BUG: never reached, each new try starts the count at 0 again
#define CD_TIMEOUT_FRAMES 3600
#define LZS_CHUNK_SECTORS 9

static void CdPlayErrorSound(u32 soundId);
static s32 ReadDiskNo(void);

static CdlATV s_CdVolume;
static s32 s_LzsSector;
static s32 s_CdSeekRetries;
static u8 s_CdBuffer[LZS_CHUNK_SECTORS * 2048];
#ifdef CD_SMALL_DATA
// The timeout counters and chunk length stay in regular BSS after the sector buffer.
static struct {
    s32 lastVSync;
    s32 waitFrames;
} s_CdTimeout;
#define s_CdLastVSync s_CdTimeout.lastVSync
#define s_CdWaitFrames s_CdTimeout.waitFrames
#ifdef __psyz
u32 g_LzsChunkSectors;
#endif
#define s_LzsChunkSectors g_LzsChunkSectors
#else
static s32 s_CdLastVSync;
static s32 s_CdWaitFrames;
static u32 s_LzsChunkSectors;
#endif

// Clears the memory banks and the clocks, leaves only Cloud in the party
void SysSavemapReset(void) {
    s32 i;

    for (i = 0; i < 5 * 256; i++) {
        Savemap.memory_bank_1[i] = 0;
    }

    for (i = 0; i < NUM_PARTY; i++) {
        Savemap.partyID[i] = CHAR_EMPTY;
        Savemap.memory_bank_2[BANK2_FIELD_PARTY + i] = CHAR_EMPTY;
    }

    Savemap.phs_visibility_mask = 1; // Only Cloud is visible.
    g_FieldMusicLock = 0;
    g_MovieLock = 0;
    g_BattleLock = 0;
    Savemap.partyID[0] = CHAR_CLOUD;
    Savemap.memory_bank_2[BANK2_FIELD_PARTY] = CHAR_CLOUD;
    Savemap.memory_bank_4[BANK4_PLACE_NAME] = TEXT_END;  // no name
    Savemap.memory_bank_1[BANK1_MENU_VISIBLE_LO] = 0xFF; // Menu visibility, 2 bytes.
    Savemap.memory_bank_1[BANK1_MENU_VISIBLE_HI] = 0xFF;
    Savemap.time = 0;
    Savemap.countdown_timer_seconds = 0;
    g_FieldState.nFadeRedStart = 0;
    g_FieldState.nFadeGreenStart = 0;
    g_FieldState.nFadeBlueStart = 0;
    g_FieldState.movieCamDisabled = 0;
    g_PartyUpdatedByFieldScript = 0;
}

void SysCdromInit(void) {
    u8 mode = CdlModeSpeed;

    while (!CdInit()) {
    }
    g_CdRequest.op = CDOP_IDLE;
    CdSetDebug(0);
    SysMovieInit();
    CdControlB(CdlSetmode, &mode, NULL); // the original passes the value as an address
    VSync(3);
    g_CdRequest.disc = ReadDiskNo();
    SysMovieLoadMovieSettings();
}

void SysCdromShutdown(void) {
    SystemCdromAbortLoading();
    while (SystemCdromReadChain()) {
    }
    CdFlush();
    CdReset(0);
}

void SysCdromSetVolume(s32 left, s32 leftToRight, s32 right, s32 rightToLeft) {
#ifndef RETAIL_JP
    if (g_AkaoBgmLanes[0].stereoMono & AKAO_STEREO) {
#endif
        s_CdVolume.val0 = left;
        s_CdVolume.val1 = leftToRight;
        s_CdVolume.val2 = right;
        s_CdVolume.val3 = rightToLeft;
#ifndef RETAIL_JP
    } else {
#ifdef RETAIL_JP_INT
        // In mono, International sends only the left channel to both outputs.
        s_CdVolume.val0 = left;
        s_CdVolume.val1 = left;
        s_CdVolume.val2 = 0;
        s_CdVolume.val3 = 0;
#elif defined(RETAIL_DISC)
        s_CdVolume.val0 = left / 2;
        s_CdVolume.val1 = left / 2;
        s_CdVolume.val2 = right / 2;
        s_CdVolume.val3 = right / 2;
#else
        s_CdVolume.val0 = left;
        s_CdVolume.val1 = left;
        s_CdVolume.val2 = right;
        s_CdVolume.val3 = right;
#endif
    }
#endif
    CdMix(&s_CdVolume);
}

static void SysCdromSetChainParam(int op, int sector, size_t len, u32* dst, void (*cb)()) {
    s32 nextOp;

    do {
        nextOp = SystemCdromReadChain();
        switch (nextOp) {
        case CDOP_MOVIE_PLAY:
        case CDOP_MOVIE_BUFFER:
        case CDOP_MOVIE_READY:
            SysMovieAbortPlay();
            break;
        case CDOP_PAUSE_SYNC:
            CdControl(CdlPause, NULL, NULL);
            break;
        }
    } while (nextOp);
    CdIntToPos(sector, &g_CdRequest.loc);
    g_CdRequest.sectors = (len + 2047) / 2048;
    g_CdRequest.dst = dst;
    g_CdRequest.callback = cb;
    g_CdRequest.op = op;
}

int SysCdromStartSeek(int sectorNo, void (*cb)()) {
    SysCdromSetChainParam(CDOP_SEEK, sectorNo, 0, NULL, cb);
    return 0;
}

// Unused in the original.
int SysCdromSetLocation(int sectorNo) {
    SysCdromSetChainParam(CDOP_IDLE, sectorNo, 0, NULL, NULL);
    while (CdControl(CdlSetloc, (u_char*)&g_CdRequest.loc, NULL) == 0) {
    }
    return 0;
}

int SystemLoadFileBySector(int sectorNo, size_t size, u32* dst, void (*cb)()) {
    SysCdromSetChainParam(CDOP_READ_SEEK, sectorNo, size, dst, cb);
    return 0;
}

int SysCdromStartLoadLzs(int sectorNo, size_t size, u32* dst, void (*cb)()) {
    SysCdromSetChainParam(CDOP_LZS_SEEK, sectorNo, size, dst, cb);
    s_LzsSector = sectorNo;
    SysCdromSetLzsExtract(s_CdBuffer, dst);
    return 0;
}

// Unused in the original.
int SysCdromSeek(int sectorNo, void (*cb)()) {
    while (SysCdromStartSeek(sectorNo, cb)) {
    }
    while (SystemCdromReadChain()) {
        VSync(0);
    }
    return 0;
}

int SysCdromLoadFile(int sectorNo, size_t size, u32* dst, void (*cb)()) {
    while (SystemLoadFileBySector(sectorNo, size, dst, cb)) {
    }
    while (SystemCdromReadChain()) {
        VSync(0);
    }
    return 0;
}

int SysCdromLoadLzs(int sectorNo, size_t size, u32* dst, void (*cb)()) {
    while (SysCdromStartLoadLzs(sectorNo, size, dst, cb)) {
    }
    while (SystemCdromReadChain()) {
        VSync(0);
    }
    return 0;
}

static void CdRequestPause(void) {
    g_CdRequest.sectors = 0;
    g_CdRequest.dst = NULL;
    g_CdRequest.callback = NULL;
    g_CdRequest.op = CDOP_PAUSE;
    SystemCdromReadChain();
}

void SystemCdromAbortLoading(void) {
    switch (g_CdRequest.op) {
    case CDOP_IDLE:
    case CDOP_STOPPED:
        return;
    case CDOP_READ:
    case CDOP_READ_WAIT:
    case CDOP_LZS_READ:
    case CDOP_LZS_READ_WAIT:
        CdSyncCallback(0);
        CdReadyCallback(0);
        break;
    case CDOP_MOVIE_PLAY:
    case CDOP_MOVIE_BUFFER:
    case CDOP_MOVIE_READY:
        SysMovieAbortPlay();
        return;
    case CDOP_SEEK:
    case CDOP_SEEK_WAIT:
    case CDOP_READ_SEEK:
    case CDOP_READ_SEEK_WAIT:
    case CDOP_LZS_SEEK:
    case CDOP_LZS_SEEK_WAIT:
    case CDOP_UNUSED_15:
    case CDOP_CALLBACK:
    case CDOP_COMPLETE:
    case CDOP_PAUSE_SYNC:
        break;
    }
    CdRequestPause();
}

void SysCdromStop(void) {
    CdControlB(CdlSetmode, NULL, NULL);
    VSync(3);
    CdControlB(CdlStop, NULL, NULL);
    g_CdRequest.op = CDOP_STOPPED;
}

// Waits for the drive after SysCdromStop and returns 0 when a game disc is back, an error code otherwise:
// 1 read error or no file with the disc number, 2 disk error, 3 lid open, 4 not a CD-ROM, 5 no disc or the drive
// does not start, 6 disc number 0.
s32 SysCdromRecover(void) {
    u8 result[8];
    CdlLOC loc;
    s32 i;
    u8 mode = CdlModeSpeed;

    if (g_CdRequest.op == CDOP_STOPPED) {
        CdControlB(CdlNop, NULL, result);
        if (result[0] & CdlStatShellOpen) {
            return 3;
        }
        i = 600;
        CdControlB(CdlStandby, NULL, NULL);
        do {
            VSync(0);
            if (--i == 0) {
                return 5;
            }
            CdControlB(CdlNop, NULL, result);
        } while (!(result[0] & CdlStatStandby));
        switch (CdDiskReady(0)) {
        case CdlDiskError:
            return 2;
        case CdlComplete:
            break;
        case CdlStatShellOpen:
            return 3;
        default:
            return 1;
        }
        switch (CdGetDiskType()) {
        case CdlOtherFormat:
            return 4;
        case CdlStatNoDisk:
            return 5;
        case CdlCdromFormat:
            break;
        case CdlStatShellOpen:
            return 3;
        default:
            return 1;
        }
        CdIntToPos(LBA_SYSTEM_CNF, &loc);
        CdControlB(CdlSeekL, (u8*)&loc, result);
        if (result[0] & CdlStatError) {
            return 1;
        }
        // The second byte is the error code of a failed command (0x40 = invalid command), but those returned above
        if (result[1] & 0x40) {
            return 1;
        }
        CdControlB(CdlSetmode, &mode, result); // as in SysCdromInit
        VSync(3);
        g_CdRequest.op = CDOP_IDLE;
        g_CdRequest.disc = ReadDiskNo();
        switch (g_CdRequest.disc) {
        case 0:
            SysCdromStop();
            return 6;
        case -1:
            SysCdromStop();
            return 1;
        default:
            SysMovieLoadMovieSettings();
            break;
        }
    }
    return 0;
}

static s32 ReadDiskNo(void) {
    CdlFILE file;
    s32 found;
    s32 res;

    while (SystemCdromReadChain()) {
    }
    do {
        // NULL when there is no such file. As a signed number a valid pointer (0x80...) is below -1, so the test finds
        // NULL, and -1, which CdSearchFile never returns.
        found = CdSearchFile(&file, DISK_NUMBER_FILE) != NULL ? 1 : 0;
        if (found <= 0) {
            if (found >= -1) {
                return -1;
            }
        }
        CdControlB(CdlSetloc, &file.pos.minute, NULL);
        CdRead(1, s_CdBuffer, CdlModeSpeed);
        do {
            res = CdReadSync(1, 0);
        } while (res > 0);
    } while (res != 0);

    // DISK0001, where [7] is '1'
    return s_CdBuffer[7] - '0';
}

s32 SYS_GetDiskNo(void) { return ReadDiskNo(); }

// For the options menu of the port. All discs have the same files at the same places, only the movies are others.
s32 HostDiscChange(s32 number) {
    if (g_CdRequest.op != CDOP_IDLE && g_CdRequest.op != CDOP_STOPPED) {
        return 0;
    }
    if (!HostDiscInsert(number)) {
        return 0;
    }
    if (g_CdRequest.op == CDOP_IDLE) { // else SysCdromRecover does it
        g_CdRequest.disc = ReadDiskNo();
        SysMovieLoadMovieSettings();
    }
    return 1;
}

s32 SysCdromGetOp(void) { return g_CdRequest.op; }

static void CdOpIdle(void) {}

static void CdOpStopped(void) {}

static void CdOpComplete(void) { g_CdRequest.op = CDOP_CALLBACK; }

static void CdOpCallback(void) {
    g_CdRequest.op = CDOP_IDLE;
    if (g_CdRequest.callback != NULL) {
        g_CdRequest.callback();
    }
}

static void CdOpSeek(void) {
    CdControlF(CdlSetloc, (u_char*)&g_CdRequest.loc);
    g_CdRequest.op = CDOP_SEEK_WAIT;
    s_CdWaitFrames = 0;
    s_CdSeekRetries = 0;
}

// These steps must expand in the handlers. A shared call changes the
// register saves and branch delay slots in the original CD state machine.
#define CD_SEEK_ERROR() {                                                                                              \
    s32* retries;                                                                                                      \
    retries = &s_CdSeekRetries;                                                                                        \
    (*retries)++;                                                                                                      \
    if (*retries >= CD_MAX_RETRIES) {                                                                                  \
        *retries = 0;                                                                                                  \
        SysCdromStop();                                                                                                \
        do {                                                                                                           \
            CdPlayErrorSound(SFX_MENU_BAD);                                                                            \
        } while (SysCdromRecover());                                                                                   \
    }                                                                                                                  \
}

// Multiple polls during the same frame count once.
#define CD_CHECK_TIMEOUT(retry) {                                                                                      \
    s32 now;                                                                                                           \
    s32* last;                                                                                                         \
    now = VSync(-1);                                                                                                   \
    last = &s_CdLastVSync;                                                                                             \
    if (*last != now) {                                                                                                \
        *last = now;                                                                                                   \
        s_CdWaitFrames++;                                                                                              \
        if (s_CdWaitFrames == CD_TIMEOUT_FRAMES) {                                                                     \
            g_CdRequest.op = (retry);                                                                                  \
            CdPlayErrorSound(SFX_MENU_BAD);                                                                            \
        }                                                                                                              \
    }                                                                                                                  \
}

static void CdOpSeekWait(void) {
    switch (CdSync(1, 0)) {
    case CdlComplete:
        g_CdRequest.op = CDOP_COMPLETE;
        break;
    case CdlDiskError:
        CD_SEEK_ERROR();
        g_CdRequest.op = CDOP_SEEK;
        break;
    default:
        CD_CHECK_TIMEOUT(CDOP_SEEK);
        break;
    }
}

static void CdOpReadSeek(void) {
    CdControlF(CdlSetloc, (u_char*)&g_CdRequest.loc);
    g_CdRequest.op = CDOP_READ_SEEK_WAIT;
    s_CdWaitFrames = 0;
    s_CdSeekRetries = 0;
}

static void CdOpReadSeekWait(void) {
    switch (CdSync(1, 0)) {
    case CdlComplete:
        g_CdRequest.op = CDOP_READ;
        break;
    case CdlDiskError:
        CD_SEEK_ERROR();
        g_CdRequest.op = CDOP_READ_SEEK;
        break;
    default:
        CD_CHECK_TIMEOUT(CDOP_READ_SEEK);
        break;
    }
}

static void CdOpRead(void) {
    if (CdRead(g_CdRequest.sectors, g_CdRequest.dst, CdlModeSpeed) == 0) {
        g_CdRequest.op = CDOP_READ_SEEK;
        CdPlayErrorSound(SFX_MACHINEGUN_HIT);
        return;
    }
    g_CdRequest.op = CDOP_READ_WAIT;
}

static void CdOpReadWait(void) {
    switch (CdReadSync(1, NULL)) {
    case 0:
        HostOverlayLoaded(g_CdRequest.dst, 0, g_CdRequest.sectors);
        g_CdRequest.op = CDOP_COMPLETE;
        break;
    case -1:
        g_CdRequest.op = CDOP_READ_SEEK;
        CdPlayErrorSound(SFX_MENU_BAD);
        break;
    }
}

static void CdOpLzsSeek(void) {
    CdControlF(CdlSetloc, (u_char*)&g_CdRequest.loc);
    g_CdRequest.op = CDOP_LZS_SEEK_WAIT;
    s_CdWaitFrames = 0;
    s_CdSeekRetries = 0;
}

static void CdOpLzsSeekWait(void) {
    switch (CdSync(1, 0)) {
    case CdlComplete:
        g_CdRequest.op = CDOP_LZS_READ;
        break;
    case CdlDiskError:
        CD_SEEK_ERROR();
        g_CdRequest.op = CDOP_LZS_SEEK;
        break;
    default:
        CD_CHECK_TIMEOUT(CDOP_LZS_SEEK);
        break;
    }
}

static void CdOpLzsRead(void) {
    s_LzsChunkSectors = g_CdRequest.sectors;
    if (s_LzsChunkSectors >= LZS_CHUNK_SECTORS) {
        s_LzsChunkSectors = LZS_CHUNK_SECTORS;
    }
    if (CdRead(s_LzsChunkSectors, (u32*)s_CdBuffer, CdlModeSpeed) == 0) {
        g_CdRequest.op = CDOP_LZS_SEEK;
        CdPlayErrorSound(SFX_MENU_BAD);
        return;
    }
    g_CdRequest.op = CDOP_LZS_READ_WAIT;
}

static void CdOpLzsReadWait(void) {
    s32* sector;
    CdRequest* request;

    switch (CdReadSync(1, NULL)) {
    case 0:
        sector = &s_LzsSector;
        request = &g_CdRequest;
        g_LzsSrc = s_CdBuffer;
        g_CdRequest.sectors -= LZS_CHUNK_SECTORS;
        *sector += LZS_CHUNK_SECTORS;
        if (SysCdromContinueLzsExtract() == 0) {
            request->op = CDOP_COMPLETE;
            return;
        }
        CdIntToPos(*sector, &request->loc);
        request->op = CDOP_LZS_SEEK;
        break;
    case -1:
        CdIntToPos(s_LzsSector, &g_CdRequest.loc);
        g_CdRequest.op = CDOP_LZS_SEEK;
        CdPlayErrorSound(SFX_MENU_BAD);
        break;
    }
}

static void CdOpPause(void) {
    CdControlF(CdlPause, NULL);
    g_CdRequest.op = CDOP_PAUSE_WAIT;
    s_CdWaitFrames = 0;
}

static void CdOpPauseWait(void) {
    switch (CdSync(1, 0)) {
    case CdlComplete:
        CdOpCallback();
        return;
    case CdlDiskError:
        g_CdRequest.op = CDOP_PAUSE;
        return;
    default:
        CD_CHECK_TIMEOUT(CDOP_PAUSE);
        return;
    }
}

// indexed by CdOp
void (*g_CdOpHandlers[21])(void) = {
    CdOpIdle, CdOpSeek, CdOpSeekWait, CdOpReadSeek, CdOpReadSeekWait, CdOpRead, CdOpReadWait, CdOpStopped,
    CdOpMoviePlay, CdOpMovieBuffer, CdOpIdle, CdOpLzsSeek, CdOpLzsSeekWait, CdOpLzsRead, CdOpLzsReadWait, CdOpIdle,
    CdOpCallback, CdOpComplete, CdOpIdle, CdOpPause, CdOpPauseWait,
};

// Runs the handler of the current step; call it every frame until it returns CDOP_IDLE.
u32 SystemCdromReadChain(void) {
    CdRequest* request;

    if (g_CdRequest.op >= LEN(g_CdOpHandlers)) {
        while (1) {
        }
    }
    request = &g_CdRequest;
    g_CdOpHandlers[request->op]();
    return request->op;
}

// Haruhiko Okumura's PD implementation modified to work on byte streams.
// Original macros:
#define N 4096      // Size of ring buffer
#define F 18        // Upper limit for match_length
#define THRESHOLD 2 // Encode string into position and length if match_length is greater than this

void SystemLzsDecompress(u8* src, u8* dst) {
    s32 flags, flagCount, i, j;
    u8 *copy, *copyEnd, *dstStart, *srcEnd;

    flagCount = 0;
    flags = 0;
    dstStart = dst;
    srcEnd = src + *(u32*)src + 4;
    src += 4;
    for (;;) {
        if (!flagCount) {
            flagCount = 8;
            if (src >= srcEnd) {
                return;
            }
            flags = *src++;
        }
        if (flags & 1) {
            if (src >= srcEnd) {
                return;
            }
            *dst++ = *src++;
        } else {
            if (src >= srcEnd) {
                return;
            }
            i = *src++;
            j = *src++;
            i |= (j & 0xF0) << 4;
            copyEnd = dst + (j & 0x0F) + THRESHOLD + 1;
            copy = &dst[-((dst - dstStart - (i - (N - F))) & (N - 1))];
            // BUG: may write more than the match is long, when all of it lies before the start
            for (; copy < dstStart; copy++) {
                *dst++ = 0;
            }
            for (; dst < copyEnd; copy++) {
                *dst++ = *copy;
            }
        }
        flags >>= 1;
        flagCount--;
    }
}

#undef N
#undef F
#undef THRESHOLD

static void CdPlayErrorSound(u32 soundId) {
    g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
    g_AkaoCmd.params[0] = soundId;
    g_AkaoCmd.params[1] = soundId;
    AkaoExec();
    VSync(60);
}

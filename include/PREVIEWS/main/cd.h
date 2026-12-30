#ifndef MAIN_CD_H
#define MAIN_CD_H

#include <game.h>
#include <libcd.h>

typedef enum {
    CDOP_IDLE,           // nothing in progress
    CDOP_SEEK,           // send Setloc for a request that reads nothing
    CDOP_SEEK_WAIT,      // wait for Setloc, then COMPLETE
    CDOP_READ_SEEK,      // send Setloc for a raw file read
    CDOP_READ_SEEK_WAIT, // wait for Setloc, then READ
    CDOP_READ,           // start CdRead of the whole file
    CDOP_READ_WAIT,      // wait for CdRead, then COMPLETE
    CDOP_STOPPED,        // drive stopped by SysCdromStop, SysCdromRecover recovers it
    CDOP_MOVIE_PLAY,     // movie is streaming
    CDOP_MOVIE_BUFFER,   // movie stream started, waiting for buffer to fill
    CDOP_MOVIE_READY,    // movie buffered, waiting for playback to start
    CDOP_LZS_SEEK,       // send Setloc for the next lzs chunk
    CDOP_LZS_SEEK_WAIT,  // wait for Setloc, then LZS_READ
    CDOP_LZS_READ,       // start CdRead of up to 9 sectors
    CDOP_LZS_READ_WAIT,  // wait for CdRead, extract the chunk, then LZS_SEEK or COMPLETE
    CDOP_UNUSED_15,      // never set, handler does nothing
    CDOP_CALLBACK,       // go IDLE and invoke the user callback
    CDOP_COMPLETE,       // request finished, CALLBACK on the next tick
    CDOP_PAUSE_SYNC,     // never set; the next request would pause the drive
    CDOP_PAUSE,          // send Pause to abort the current request
    CDOP_PAUSE_WAIT,     // wait for the pause, then go IDLE and invoke the callback
} CdOp;

typedef struct {
    CdOp op;
    s32 disc;
    CdlLOC loc;
    size_t sectors;
    u8 pad[0x10]; // matches CdlFILE.name layout
    u32* dst;
    void (*callback)(void);
} CdRequest;

CdRequest g_CdRequest;

// cd.c
void SysCdromSetVolume(s32 left, s32 leftToRight, s32 right, s32 rightToLeft);
void SysCdromStop(void);
s32 SysCdromRecover(void);

// movie.c
void SysMovieInit(void);
void SysMovieLoadMovieSettings(void);
void CdOpMoviePlay(void);
void CdOpMovieBuffer(void);

extern u8* g_LzsSrc; // next compressed byte of the chunk being extracted
extern u32 g_LzsChunkSectors;

void SystemCdromAbortLoading(void);
void SysSavemapReset(void);
void SysCdromInit(void);
void SysCdromShutdown(void);

#endif

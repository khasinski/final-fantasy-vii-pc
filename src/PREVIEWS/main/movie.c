//! PSYQ=3.3 COMM=true

#include <game.h>
#include <host/enhancements.h>
#include <libcd.h>
#include <libetc.h>
#include <libpress.h>
#include "main/cd.h"

typedef enum {
    MOVIE_STREAM,      // streamed from disc, with sound and camera data
    MOVIE_NONE,        // no movie
    MOVIE_MEMORY_LOOP, // loaded whole, repeats
    MOVIE_MEMORY_ONCE, // loaded whole, plays once
} MovieMode;

// Entry of MOVIE_ID.BIN.
typedef struct {
    s32 sector;
    u32 size;
    u16 x;
    u16 y;
    union {
        struct {
            u16 left;
            u16 right;
        } volume;
        struct {
            u16 width;
            u16 height;
        } size;
    } params;
    u16 frames; // the movie ends at this frame; streams count from 1, movies in memory from 0
    u16 mode;   // enum MovieMode
} MovieInfo;

typedef struct {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    u32 frames;
    u32* buffers[2]; // run-length data, one decoded while the other is filled
    u32* image;      // one decoded slice
    s32 bufferIndex;
    s32 finished;
    s32 rgb24;
    RECT slice; // next strip to load into VRAM
    RECT rect;  // of the picture, but w is its right edge in VRAM and h its lower edge
    u16 mode;   // enum MovieMode
} MovieState;

// Every streamed frame starts with the field camera to use for it.
typedef union {
    u32 words[10];
    FieldCamera camera;
} MovieCameraData;

#define STREAM_VLC_SIZE 105216
#define STREAM_SLICE_SIZE (24 * 240 * 2)
#define STREAM_RING_SECTORS 36
#define MEMORY_VLC_SIZE 51200
#define MEMORY_SLICE_SIZE (16 * 224 * 2)
#define MOVIE_TIMEOUT 0x800000 // polls before giving up on the decoder or the disc
#define MOVIE_FADE_FRAMES 15   // the sound starts to fade out this many frames before the end
#define MOVIE_READ_MODE (CdlModeStream | CdlModeSpeed | CdlModeRT | CdlModeSize1)

MovieCameraData g_MovieCameraData;
MovieState g_Movie;
MovieInfo g_MovieInfo[128];

#if defined(RETAIL_DISC) && !defined(RETAIL_JP)
#define MOVIE_INITIAL_HEADER
MovieFrameHeader g_MovieInitialHeader;
#ifndef RETAIL_USA
// The later builds address these shared variables through the GP small-data area.
MovieFrameHeader* g_MovieFrameHeader;
FieldCamera* g_MovieCamera;
DISPENV* g_CurrentDispEnv;
DRAWENV* g_CurrentDrawEnv;
s32 g_MovieFromMemory;
s32 g_MovieDrawBackground;
#endif
#endif
static u32* s_MoviePack;
static s32 s_MovieCameraRgb24;
static s32 s_MovieRgb24;
static s32 s_MovieRgb24Changed;
static s32 s_MovieFadingOut;
static u32 s_MoviePackIndex;
static u32 s_MoviePrevFrame;
static s32 s_MovieFrameDrawn;

void SysMovieInit(void) {
    // The field asks for the number of the picture before the first movie, which read low memory on the PS1.
    static MovieFrameHeader noMovie;

    g_MovieFrameHeader = &noMovie;
    DecDCTReset(0);
}

void SysMovieLoadMovieSettings(void) {
    CdlFILE file;
    s32 status;

    do {
        while (!CdSearchFile(&file, "\\MINT\\MOVIE_ID.BIN;1")) {
        }
        CdControlB(CdlSetloc, (u8*)&file.pos, NULL);
        CdRead(1, (u32*)g_MovieInfo, CdlModeSpeed);
        do {
            status = CdReadSync(1, NULL);
        } while (status > 0);
    } while (status);
}

static void MovieStartStream(void);
static void MovieStreamSliceCallback(void);
static void MoviePackSliceCallback(void);

// Starts movie number `movie` with its buffers at `buffer`; returns the first free address after them,
// or NULL if the drive is busy or there is no such movie.
void* SysMoviePlay(void* buffer, s32 movie) {
    u16 frames;

    if (g_CdRequest.op) {
        return NULL;
    }
    g_AkaoCmd.params[0] = 30;
    g_AkaoCmd.params[1] = 0x7FFF;
    if (g_CdRequest.disc == 1) {
        if (movie == 38) { // HIWIND0.MOV
            g_AkaoCmd.params[1] = 0;
        } else if (movie == 49) { // GOLD7_2.MOV
            g_AkaoCmd.params[1] = 0x1800;
        }
    }
    g_AkaoCmd.opcode = AKAO_CD_VOL_SLIDE_FROM_CURR;
    AkaoExec();
    DecDCTReset(1);
    g_Movie.bufferIndex = 0;
    g_Movie.rgb24 = 0;
    g_Movie.finished = 0;
    g_Movie.mode = g_MovieInfo[movie].mode;
#ifdef MOVIE_INITIAL_HEADER
    // The first real header arrives asynchronously from the stream.
    g_MovieInitialHeader.id = 0;
    g_MovieInitialHeader.width = 320;
    g_MovieInitialHeader.height = 224;
    g_MovieFrameHeader = &g_MovieInitialHeader;
    s_MovieFrameDrawn = 0;
    g_MovieInitialHeader.type = 0;
    g_MovieInitialHeader.secCount = 0;
    g_MovieInitialHeader.nSectors = 0;
    g_MovieInitialHeader.frameSize = 0;
    g_MovieInitialHeader.dummy1 = 0;
    g_MovieInitialHeader.dummy2 = 0;
    g_MovieInitialHeader.frameCount = 0;
    s_MoviePackIndex = 1;
    s_MoviePrevFrame = 0;
#else
    s_MovieFrameDrawn = 0;
    s_MoviePrevFrame = 0;
    s_MoviePackIndex = 1;
#ifdef RETAIL_JP
    // Clears the count of the previous movie before the first frame is requested.
    g_MovieFrameHeader->frameCount = 0;
#endif
#endif
    switch (g_Movie.mode) {
    case MOVIE_NONE:
        return NULL;
    case MOVIE_STREAM:
        g_Movie.x = g_MovieInfo[movie].x;
        g_Movie.y = g_MovieInfo[movie].y;
        frames = g_MovieInfo[movie].frames;
        g_Movie.buffers[0] = (u32*)buffer;
        buffer += STREAM_VLC_SIZE;
        g_Movie.buffers[1] = (u32*)buffer;
        buffer += STREAM_VLC_SIZE;
        g_Movie.image = (u32*)buffer;
        buffer += STREAM_SLICE_SIZE;
        g_Movie.width = 320;
        g_Movie.height = 224;
        g_Movie.frames = frames;
        StSetRing((u32*)buffer, STREAM_RING_SECTORS);
        buffer += STREAM_RING_SECTORS * 2048;
        g_MovieCamera = &g_MovieCameraData.camera;
        DecDCToutCallback(MovieStreamSliceCallback);
        StSetStream(1, 0, -1, NULL, NULL);
        SysCdromStartSeek(g_MovieInfo[movie].sector, MovieStartStream);
        SysCdromSetVolume(g_MovieInfo[movie].params.volume.left, 0, g_MovieInfo[movie].params.volume.right, 0);
        g_MovieFromMemory = 0;
        g_MovieDrawBackground = 0;
        break;
    case MOVIE_MEMORY_LOOP:
    case MOVIE_MEMORY_ONCE:
        g_Movie.x = g_MovieInfo[movie].x;
        g_Movie.y = g_MovieInfo[movie].y;
        g_Movie.frames = g_MovieInfo[movie].frames;
        g_Movie.width = g_MovieInfo[movie].params.size.width;
        g_Movie.height = g_MovieInfo[movie].params.size.height;
        s_MoviePack = (u32*)buffer;
        buffer += ((g_MovieInfo[movie].size + 3) >> 2) * 4;
        g_Movie.buffers[0] = (u32*)buffer;
        buffer += MEMORY_VLC_SIZE;
        g_Movie.buffers[1] = (u32*)buffer;
        buffer += MEMORY_VLC_SIZE;
        g_Movie.image = (u32*)buffer;
        buffer += MEMORY_SLICE_SIZE;
        DecDCToutCallback(MoviePackSliceCallback);
        SysCdromSetVolume(255, 0, 255, 0);
        StSetStream(0, 0, -1, NULL, NULL);
        SystemLoadFileBySector(g_MovieInfo[movie].sector, g_MovieInfo[movie].size, s_MoviePack, MovieStartStream);
        g_MovieFromMemory = 1;
        g_MovieDrawBackground = 1;
        break;
    }
    HostMovieStart(g_CdRequest.disc, movie);
    return buffer;
}

void CdOpMovieBuffer(void) {
    s16 free;
    s16 filled;

    if (g_CdRequest.op != CDOP_MOVIE_BUFFER) {
        return;
    }
    if (g_Movie.mode == MOVIE_STREAM) {
        StRingStatus(&free, &filled);
        if (filled < 8) {
            return;
        }
    }
    g_CdRequest.op = CDOP_MOVIE_READY;
    g_CurrentDispEnv->isrgb24 = 0;
    s_MovieRgb24Changed = 0;
    s_MovieRgb24 = 0;
    s_MovieCameraRgb24 = 0;
    g_Movie.rgb24 = 0;
}

static u32* MovieGetNextFrame(void);

// Decodes the first frame once enough is buffered; returns the CD step, CDOP_MOVIE_PLAY when playing,
// or 0 if no frame came.
s32 SysMovieStartPlay(void) {
    u32 i;
    u16 rgb24;
    u32* data;
    u32* camera;

    if (g_CdRequest.op == CDOP_MOVIE_READY) {
        if (g_Movie.mode == MOVIE_STREAM) {
            i = MOVIE_TIMEOUT;
            while (!(data = MovieGetNextFrame())) {
                if (!--i) {
                    return 0;
                }
            }
#ifndef RETAIL_DISC
            g_MovieFrameHeader->frameCount = 0;
#endif
            for (i = 0, camera = g_MovieCameraData.words; i < LEN(g_MovieCameraData.words); i++) {
                *camera++ = *data++;
            }
            if (s_MovieRgb24Changed) {
                s_MovieRgb24Changed = 0;
                g_Movie.rgb24 = s_MovieRgb24;
            } else if (s_MovieCameraRgb24 != (rgb24 = g_MovieCameraData.camera.rgb24)) {
                s_MovieCameraRgb24 = rgb24;
                s_MovieRgb24 = rgb24;
                s_MovieRgb24Changed = 1;
            }
            DecDCTvlc(data, g_Movie.buffers[g_Movie.bufferIndex]);
            StFreeRing(data);
        } else {
            DecDCTvlc(SysCdromGetPackPointer(s_MoviePack, 0), g_Movie.buffers[g_Movie.bufferIndex]);
        }
        g_CdRequest.op = CDOP_MOVIE_PLAY;
        s_MovieFadingOut = 0;
    }
    return g_CdRequest.op;
}

inline void SysMovieAbortPlay(void) {
    RECT rect;

    if (g_CdRequest.op > CDOP_MOVIE_READY) {
        return;
    }
    if (g_CdRequest.op < CDOP_MOVIE_PLAY) {
        return;
    }
    CdControl(CdlPause, NULL, NULL);
    if (g_Movie.mode == MOVIE_STREAM) {
        StUnSetRing();
    }
    DecDCToutCallback(NULL);
    g_CdRequest.op = CDOP_IDLE;
    g_MovieFromMemory = 0;
    g_MovieDrawBackground = 0;
    HostMovieEnd();
    if (g_CurrentDispEnv->isrgb24) {
        rect.x = 0;
        rect.y = 0;
        rect.w = g_CurrentDrawEnv->clip.w * 3 / 2;
        rect.h = 480;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
    }
}

static void MovieRestartStream(CdlLOC* loc);
static s32 MovieDecodeNextFrame(void);
static void MovieWaitFrameDrawn(void);

void CdOpMoviePlay(void) {
    CdlLOC loc;
    u16 x;
    u16 y;
    s16 right;

    g_CurrentDispEnv->isrgb24 = s_MovieRgb24;
    x = g_CurrentDrawEnv->clip.x;
    g_Movie.rect.x = x;
    y = g_CurrentDrawEnv->clip.y;
    g_Movie.rect.y = y;
    right = (u16)g_CurrentDrawEnv->clip.x + g_Movie.width;
    g_Movie.rect.w = right;
    g_Movie.rect.h = (u16)g_CurrentDrawEnv->clip.y + g_Movie.height;
    g_Movie.slice.x = x + g_Movie.x;
    g_Movie.slice.y = y + g_Movie.y;
    g_Movie.slice.h = g_Movie.height;
    if (!g_Movie.rgb24) {
        g_Movie.slice.w = 16;
    } else {
        g_Movie.slice.w = 24;
        g_Movie.rect.w = right * 3 / 2;
    }
    switch (g_Movie.mode) {
    case MOVIE_STREAM:
        DecDCTin(g_Movie.buffers[g_Movie.bufferIndex], g_Movie.rgb24);
        DecDCTout(g_Movie.image, g_Movie.slice.w * g_Movie.slice.h / 2);
        while (!MovieDecodeNextFrame()) {
            StSetMask(1, StGetBackloc(&loc), -1);
            MovieRestartStream(&loc);
        }
        MovieWaitFrameDrawn();
        HostMovieFrame(g_CurrentDrawEnv->clip.y, g_MovieFrameHeader->frameCount);
        if (HostMovieShouldSkip(g_Pad0KeysPressed)) {
            g_MovieFrameHeader->frameCount = g_Movie.frames;
            g_Movie.finished = 1;
        }
        if (g_Movie.finished == 1) {
            SysMovieAbortPlay();
        }
        if (!s_MovieFadingOut && g_MovieFrameHeader->frameCount >= g_Movie.frames - MOVIE_FADE_FRAMES) {
            g_AkaoCmd.opcode = AKAO_CD_VOL_SLIDE_FROM_CURR;
            g_AkaoCmd.params[0] = 30;
            g_AkaoCmd.params[1] = 0;
            AkaoExec();
            s_MovieFadingOut = 1;
        }
        break;
    case MOVIE_MEMORY_LOOP:
        DecDCTin(g_Movie.buffers[g_Movie.bufferIndex], 2);
        DecDCTout(g_Movie.image, g_Movie.slice.w * g_Movie.slice.h / 2);
        g_Movie.bufferIndex = !g_Movie.bufferIndex;
        DecDCTvlc(SysCdromGetPackPointer(s_MoviePack, s_MoviePackIndex), g_Movie.buffers[g_Movie.bufferIndex]);
        if (s_MoviePackIndex++ >= g_Movie.frames) {
            s_MoviePackIndex = 0;
        }
        MovieWaitFrameDrawn();
        break;
    case MOVIE_MEMORY_ONCE:
        DecDCTin(g_Movie.buffers[g_Movie.bufferIndex], 2);
        DecDCTout(g_Movie.image, g_Movie.slice.w * g_Movie.slice.h / 2);
        g_Movie.bufferIndex = !g_Movie.bufferIndex;
        DecDCTvlc(SysCdromGetPackPointer(s_MoviePack, s_MoviePackIndex), g_Movie.buffers[g_Movie.bufferIndex]);
        // The last frame is decoded too, but the movie ends before it is shown
        if (s_MoviePackIndex++ >= g_Movie.frames) {
            SysMovieAbortPlay();
        }
        MovieWaitFrameDrawn();
        break;
    }
}

static void MovieRestartStream(CdlLOC* loc) {
#ifdef RETAIL_DISC
    u8 mode = CdlModeSpeed;

    do {
        while (!CdControl(CdlSetloc, (u8*)loc, NULL)) {
        }
        while (!CdControl(CdlSetmode, &mode, NULL)) {
        }
        VSync(3);
    } while (!CdRead2(MOVIE_READ_MODE));
#else
    while (!CdControl(CdlSetloc, (u_char*)loc, NULL) || !CdRead2(MOVIE_READ_MODE)) {
    }
#endif
}

// The drive reached the movie: streams it, or goes on at once when it is in memory already.
static void MovieStartStream(void) {
#ifndef RETAIL_DISC
    u_char mode[8];

    mode[0] = CdlModeSpeed;
#endif
    g_CdRequest.op = CDOP_MOVIE_BUFFER;
    if (g_Movie.mode != MOVIE_STREAM) {
        return;
    }
    while (!CdRead2(MOVIE_READ_MODE)) {
        while (!CdControl(CdlSetloc, (u_char*)&g_CdRequest.loc, NULL)) {
        }
#ifndef RETAIL_DISC
        while (!CdControl(CdlSetmode, mode, NULL)) {
        }
        VSync(3);
#endif
    }
}

static u32* MovieGetNextFrame(void) {
    u32* data;
    s32 retries = MOVIE_TIMEOUT;
    s32 width;

    while (StGetNext(&data, (u_long**)&g_MovieFrameHeader)) {
        if (!--retries) {
            return NULL;
        }
    }
    if (g_MovieFrameHeader->frameCount >= g_Movie.frames) {
        g_Movie.finished = 1;
    }
    if (s_MoviePrevFrame >= g_MovieFrameHeader->frameCount) {
        g_Movie.finished = 1;
    }
    width = g_MovieFrameHeader->width;
    if (g_Movie.width != width || g_Movie.height != g_MovieFrameHeader->height) {
        g_Movie.width = width;
        g_Movie.height = g_MovieFrameHeader->height;
        if (!g_Movie.rgb24) {
            g_Movie.rect.w = g_Movie.width;
            g_Movie.rect.h = g_Movie.height;
            g_Movie.slice.h = g_Movie.height;
        } else {
            g_Movie.rect.w = width * 3 / 2;
            g_Movie.rect.h = g_Movie.height;
            g_Movie.slice.h = g_Movie.height;
        }
    }
    s_MoviePrevFrame = g_MovieFrameHeader->frameCount;
    return data;
}

static s32 MovieDecodeNextFrame(void) {
    u32 i = MOVIE_TIMEOUT;
    u16 rgb24;
    u32* data;
    u32* camera;

    while (!(data = MovieGetNextFrame())) {
        if (!--i) {
            return 0;
        }
    }
    for (i = 0, camera = g_MovieCameraData.words; i < LEN(g_MovieCameraData.words); i++) {
        *camera++ = *data++;
    }
    if (s_MovieRgb24Changed) {
        s_MovieRgb24Changed = 0;
        g_Movie.rgb24 = s_MovieRgb24;
    } else if (s_MovieCameraRgb24 != (rgb24 = g_MovieCameraData.camera.rgb24)) {
        s_MovieCameraRgb24 = rgb24;
        s_MovieRgb24 = rgb24;
        s_MovieRgb24Changed = 1;
    }
    g_Movie.bufferIndex = !g_Movie.bufferIndex;
    DecDCTvlc(data, g_Movie.buffers[g_Movie.bufferIndex]);
    StFreeRing(data);
    return 1;
}

static void MovieStreamSliceCallback(void) {
    if (StCdIntrFlag) {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    LoadImage(&g_Movie.slice, g_Movie.image);
    g_Movie.slice.x += g_Movie.slice.w;
    if (g_Movie.slice.x < g_Movie.rect.w) {
        DecDCTout(g_Movie.image, g_Movie.slice.w * g_Movie.slice.h / 2);
    } else {
        s_MovieFrameDrawn = 1;
    }
}

static void MovieWaitFrameDrawn(void) {
    s32 retries;

    if (g_CdRequest.op != CDOP_MOVIE_PLAY) {
        return;
    }
    retries = MOVIE_TIMEOUT;
    while (!s_MovieFrameDrawn) {
        retries--;
        if (!retries) {
            s_MovieFrameDrawn = 1;
            g_Movie.slice.x = g_Movie.rect.x + g_Movie.x;
            g_Movie.slice.y = g_Movie.rect.y + g_Movie.y;
        }
    }
    s_MovieFrameDrawn = 0;
}

static void MoviePackSliceCallback(void) {
    LoadImage(&g_Movie.slice, g_Movie.image);
    g_Movie.slice.x += g_Movie.slice.w;
    if (g_Movie.slice.x < g_Movie.rect.w) {
        DecDCTout(g_Movie.image, g_Movie.slice.w * g_Movie.slice.h / 2);
    } else {
        s_MovieFrameDrawn = 1;
    }
}

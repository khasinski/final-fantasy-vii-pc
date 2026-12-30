#include <host/enhancements.h>
#include "settings.h"
#include <SDL3/SDL.h>
#include <libgpu.h>
#include <psyz/gpu.h>
#include <psyz/overlay_sdl3.h>
#include <psyz/video.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#include "../../third_party/stb/stb_truetype.h"
#include "../../third_party/fonts/ibm_plex_sans.ttf.inc"

#define PAD_CROSS 0x0040
#define PAD_START 0x0800
#define PAD_DIRECTIONS 0xF000

static s32 s_MovieDisc;
static s32 s_MovieId = -1;
static s32 s_MovieActive;
static s32 s_SummonActive;
static char s_UserDataDir[2048];
static s32 s_UserDataResolved;
static s32 s_PortableMode;

static int DirExists(const char* path) {
    struct stat st;

    return path != NULL && *path != '\0' && stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

static int FileExists(const char* path) {
    struct stat st;

    return path != NULL && *path != '\0' && stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

void HostEnablePortableMode(void) {
    s_PortableMode = 1;
    s_UserDataResolved = 0;
}

const char* HostUserDataDir(void) {
    if (!s_UserDataResolved) {
        const char* base = SDL_GetBasePath();
        char marker[2048];

        s_UserDataResolved = 1;
        s_UserDataDir[0] = '\0';
        if (base != NULL) {
            snprintf(marker, sizeof(marker), "%sportable.txt", base);
            if (s_PortableMode || FileExists(marker)) {
                snprintf(s_UserDataDir, sizeof(s_UserDataDir), "%suserdata/", base);
                SDL_CreateDirectory(s_UserDataDir);
            }
        }
        if (s_UserDataDir[0] == '\0') {
            char* pref = SDL_GetPrefPath("", "Final Fantasy VII PC");

            if (pref != NULL) {
                snprintf(s_UserDataDir, sizeof(s_UserDataDir), "%s", pref);
                SDL_free(pref);
            }
        }
    }
    return s_UserDataDir;
}

static s32 s_WidescreenScene;
static s32 s_PendingWsValid;
static s32 s_PendingWsBufferY;
static s32 s_PendingWsLeft;
static s32 s_PendingWsRight;
static s32 s_LastWsValid;
static s32 s_LastWsLeft;
static s32 s_LastWsRight;

s32 HostWidescreen(void) { return g_Settings[SETTING_WIDESCREEN] != 0 && s_WidescreenScene != 0; }

void HostWidescreenSetScene(s32 active) {
    s_WidescreenScene = active != 0;
    if (!s_WidescreenScene) {
        s_PendingWsValid = 0;
        s_LastWsValid = 0;
    }
    Psyz_VideoSetWidescreen(g_Settings[SETTING_WIDESCREEN] && s_WidescreenScene);
}

void HostWidescreenApplySetting(void) {
    Psyz_VideoSetWidescreen(g_Settings[SETTING_WIDESCREEN] && s_WidescreenScene);
}

void HostFieldWidescreenBounds(s32 bufferY, s32 left, s32 right) {
    if (HostWidescreen()) {
        s_PendingWsValid = 1;
        s_PendingWsBufferY = bufferY;
        s_PendingWsLeft = left;
        s_PendingWsRight = right;
    }
}

void HostFieldWidescreenCommit(void) {
    if (HostWidescreen() && s_PendingWsValid) {
        Psyz_VideoSetWidescreenPicture(s_PendingWsBufferY, s_PendingWsLeft, s_PendingWsRight);
        s_LastWsLeft = s_PendingWsLeft;
        s_LastWsRight = s_PendingWsRight;
        s_LastWsValid = 1;
        s_PendingWsValid = 0;
    }
}

void HostFieldWidescreenPreserve(s32 bufferY) {
    if (HostWidescreen() && s_LastWsValid) {
        Psyz_VideoSetWidescreenPicture(bufferY, s_LastWsLeft, s_LastWsRight);
    }
}

void HostResetWidescreenPicture(s32 bufferY) {
    s_PendingWsValid = 0;
    s_LastWsValid = 0;
    if (HostWidescreen()) {
        Psyz_VideoSetWidescreenPicture(bufferY, 0, 0);
    }
}

static const char* FmvRootDir(void) {
    static char dir[2048];
    const char* env = getenv("FF7_FMV_DIR");

    if (env != NULL && *env != '\0') {
        return env;
    }
    snprintf(dir, sizeof(dir), "%sfmv", HostUserDataDir());
    return DirExists(dir) ? dir : NULL;
}

static int FindMovieFramePath(s32 disc, s32 movieId, u32 frameIndex, char* out, size_t outSize) {
    const char* root = FmvRootDir();
    static const char* const exts[] = {"webp", "png"};
    int i;

    if (root == NULL || movieId < 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        snprintf(out, outSize, "%s/disc%d_%03d/%06u.%s", root, disc, movieId, frameIndex, exts[i]);
        if (FileExists(out)) {
            return 1;
        }
        snprintf(out, outSize, "%s/%03d/%06u.%s", root, movieId, frameIndex, exts[i]);
        if (FileExists(out)) {
            return 1;
        }
    }
    return 0;
}

void HostMovieStart(s32 disc, s32 movieId) {
    s_MovieDisc = disc;
    s_MovieId = movieId;
    s_MovieActive = 1;
}

void HostMovieFrame(s32 pageY, u32 frameIndex) {
    char path[2300];
    u32 k;

    if (!s_MovieActive) {
        return;
    }
    if (FindMovieFramePath(s_MovieDisc, s_MovieId, frameIndex, path, sizeof(path))) {
        Psyz_VideoSetMovieFrame(pageY, path);
    } else {
        Psyz_VideoSetMovieFrame(pageY, NULL);
    }
    for (k = 1; k <= PSYZ_MOVIE_PREFETCH_MAX; k++) {
        if (FindMovieFramePath(s_MovieDisc, s_MovieId, frameIndex + k, path, sizeof(path))) {
            Psyz_VideoPrefetchMovieFrame(path);
        }
    }
}

void HostMovieEnd(void) {
    if (!s_MovieActive) {
        return;
    }
    s_MovieActive = 0;
    s_MovieId = -1;
    Psyz_VideoSetMovieFrame(-1, NULL);
}

s32 HostMovieShouldSkip(u32 newlyPressedPad) {
    return g_Settings[SETTING_SKIP_MOVIES] && (newlyPressedPad & PAD_START) != 0;
}

static int AnalogStickMagnitude(void) {
    SDL_JoystickID* pads = SDL_GetGamepads(NULL);
    int maxMag = 0;
    int i;

    if (pads == NULL) {
        return 0;
    }
    for (i = 0; pads[i] != 0; i++) {
        SDL_Gamepad* pad = SDL_GetGamepadFromID(pads[i]);
        int x;
        int y;
        int mag;

        if (pad == NULL) {
            continue;
        }
        x = abs(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX));
        y = abs(SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY));
        mag = x > y ? x : y;
        if (mag > maxMag) {
            maxMag = mag;
        }
    }
    SDL_free(pads);
    return maxMag;
}

s32 HostFieldShouldRun(s32 crossHeld) {
    static const int s_Thresholds[] = {16384, 21299, 26214, 31129}; // 50%, 65%, 80%, 95%
    int stickMag = AnalogStickMagnitude();

    if (stickMag > 8000) {
        return stickMag >= s_Thresholds[g_Settings[SETTING_RUN_THRESHOLD]];
    }
    if (g_Settings[SETTING_AUTO_RUN]) {
        return !crossHeld;
    }
    return crossHeld != 0;
}

s32 HostSkipIntro(void) { return g_Settings[SETTING_SKIP_INTRO] != 0; }

s32 HostEncounterMode(void) { return g_Settings[SETTING_ENCOUNTERS]; }

s32 HostSaveAnywhere(void) { return g_Settings[SETTING_SAVE_ANYWHERE] != 0; }

void HostSetSummonActive(s32 active) {
    static const unsigned s_SummonSpeeds[] = {1, 2, 4};

    active = active != 0;
    if (active == s_SummonActive) {
        return;
    }
    s_SummonActive = active;
    if (active && g_Settings[SETTING_FAST_SUMMONS] > 0) {
        unsigned target = s_SummonSpeeds[g_Settings[SETTING_FAST_SUMMONS]];
        unsigned base = (unsigned)(g_Settings[SETTING_SPEED] + 1);
        Psyz_VideoSetSpeed(target > base ? target : base);
    } else if (!FastForwardActive()) {
        ApplySetting(SETTING_SPEED);
    }
}

s32 HostInterpolationEnabled(void) { return g_Settings[SETTING_INTERPOLATION] != 0; }

void HostInterpolationBeginFrame(void) {
    if (g_Settings[SETTING_INTERPOLATION]) {
        Psyz_GpuBeginInterpolationFrame();
    }
}

void HostInterpolationRegisterPair(const void* a, const void* b) {
    if (g_Settings[SETTING_INTERPOLATION]) {
        Psyz_GpuEnsureInterpolationPair(a, b);
    }
}

void HostInterpolationRegisterBgPair(const void* a, const void* b) {
    if (g_Settings[SETTING_INTERPOLATION]) {
        Psyz_GpuEnsureInterpolationBackgroundPair(a, b);
    }
}

void HostInterpolationCamera(s32 x, s32 y) {
    if (g_Settings[SETTING_INTERPOLATION]) {
        Psyz_GpuSetInterpolationCamera(x, y);
    }
}

void HostInterpolationPreparePresent(s32 nextY) {
    if (g_Settings[SETTING_INTERPOLATION]) {
        Psyz_GpuPrepareInterpolatedPresent(nextY);
    }
}

void HostInterpolationReset(void) {
    Psyz_GpuResetInterpolation();
    Psyz_GpuClearInterpolationPackets();
}

s32 HostHdFontEnabled(void) { return g_Settings[SETTING_HD_FONT] != 0; }

// 78-slot HD font atlas (416x520 RGBA = 8x10 cells of 52x52 with 2px gutter).
#define HD_FONT_W 416
#define HD_FONT_H 520
#define HD_FONT_CELL 52
#define HD_FONT_BYTES (HD_FONT_W * HD_FONT_H * 4)
#define HD_FONT_MARKERS 2048

typedef struct {
    OT_TYPE tag;
    u_long command;
} HdFontMarker;

static u8* s_HdFontRgba;
static u8 s_HdFontSupported[78];
static s32 s_HdFontUploaded;
static s32 s_HdFontHandlerRegistered;
static HdFontMarker s_HdFontMarkers[HD_FONT_MARKERS];
static u32 s_HdFontMarkerPos;

// Maps FF7 USA font code (ascii - 0x20) to slot 0..77, or -1 if unmapped.
static s32 Ff7GlyphToSlot(u32 ch) {
    static const char s_Punct[] = "!\"%&'()+,-./:;?=";
    s32 i;

    if (ch >= 16 && ch <= 25) { // '0'..'9'
        return (s32)(ch - 16);
    }
    if (ch >= 33 && ch <= 58) { // 'A'..'Z'
        return 10 + (s32)(ch - 33);
    }
    if (ch >= 65 && ch <= 90) { // 'a'..'z'
        return 36 + (s32)(ch - 65);
    }
    for (i = 0; s_Punct[i] != '\0'; i++) {
        if (ch == (u32)(s_Punct[i] - 0x20)) {
            return 62 + i;
        }
    }
    return -1;
}

static int HdFontCommandHandler(const u_long* words, int available, void* userdata) {
    unsigned bits;
    (void)userdata;

    if (available < 1) {
        return -1;
    }
    bits = (unsigned)words[0];
    if ((bits & 0xFF000000u) == 0xF9000000u) {
        Psyz_GpuSelectFontGlyph(0, bits & 0xFFu, 0, 12);
    }
    return 1;
}

void HostHdFontBuildFromVram(const u16* vram, s32 vramStride, s32 pageX, s32 pageY, s32 clutX, s32 clutY) {
    stbtt_fontinfo info;
    int fontOffset;
    u32 ch;

    if (s_HdFontRgba == NULL) {
        s_HdFontRgba = calloc(1, HD_FONT_BYTES);
    } else {
        memset(s_HdFontRgba, 0, HD_FONT_BYTES);
    }
    memset(s_HdFontSupported, 0, sizeof(s_HdFontSupported));
    if (s_HdFontRgba == NULL) {
        return;
    }
    fontOffset = stbtt_GetFontOffsetForIndex(ibm_plex_sans_ttf, 0);
    if (fontOffset < 0 || !stbtt_InitFont(&info, ibm_plex_sans_ttf, fontOffset)) {
        return;
    }
    {
        int ascent, descent, lineGap;
        float baseScale = stbtt_ScaleForPixelHeight(&info, 42.0f);
        int baselineY;

        stbtt_GetFontVMetrics(&info, &ascent, &descent, &lineGap);
        baselineY = (int)SDL_roundf((float)ascent * baseScale) + 2;
        if (baselineY > 40) {
            baselineY = 40;
        }
        for (ch = 0; ch < 96; ch++) {
            s32 slot = Ff7GlyphToSlot(ch);
            int cp = (int)(ch + 0x20u);
            s32 gx, gy, u0, v0;
            s32 minx = 12, miny = 12, maxx = -1, maxy = -1;
            s32 peak = 0, dark = 31;
            int bw, bh, x0, y0, x1, y1;
            float scale = baseScale;
            unsigned char* bitmap;
            const int contour = 2;

            if (slot < 0) {
                continue;
            }
            u0 = (s32)(ch % 21) * 12;
            v0 = (s32)(ch / 21) * 12;
            for (gy = 0; gy < 12; gy++) {
                for (gx = 0; gx < 12; gx++) {
                    s32 tu = u0 + gx;
                    u16 word = vram[(pageY + v0 + gy) * vramStride + pageX + tu / 4];
                    u32 idx = (word >> ((tu & 3) * 4)) & 0xFu;
                    u16 col = vram[clutY * vramStride + clutX + idx];

                    if (col != 0) {
                        s32 r = col & 31;
                        if (r > peak) peak = r;
                        if (r < dark) dark = r;
                        if (gx < minx) minx = gx;
                        if (gx > maxx) maxx = gx;
                        if (gy < miny) miny = gy;
                        if (gy > maxy) maxy = gy;
                    }
                }
            }
            if (maxx < minx || maxy < miny) {
                continue;
            }
            {
                int boxw = (maxx - minx + 1) * 4;
                int maxW = 48 - 2 * contour;
                int maxH = 48 - 2 * contour;

                stbtt_GetCodepointBitmapBox(&info, cp, scale, scale, &x0, &y0, &x1, &y1);
                bw = x1 - x0;
                bh = y1 - y0;
                if (bw <= 0 || bh <= 0) {
                    continue;
                }
                // Only shrink if a glyph is wider than its original FF7 cell (plus small slack) or taller than 44px.
                {
                    int limitW = boxw > 24 ? boxw : 24;
                    if (limitW > maxW) {
                        limitW = maxW;
                    }
                    if (bw > limitW) {
                        scale *= (float)limitW / (float)bw;
                    }
                    if (bh > maxH) {
                        float sh = (float)maxH / (float)bh;
                        if (sh < 1.0f) {
                            scale *= sh;
                        }
                    }
                }
                bitmap = stbtt_GetCodepointBitmap(&info, scale, scale, cp, &bw, &bh, &x0, &y0);
                if (!bitmap) {
                    continue;
                }
                if (bw > 0 && bh > 0 && bw <= maxW && bh <= maxH) {
                    int cellLeft = (slot % 8) * HD_FONT_CELL + 2;
                    int cellTop = (slot / 8) * HD_FONT_CELL + 2;
                    int localX = minx * 4 + (boxw - bw) / 2;
                    int localY = baselineY + y0;
                    int left, top;
                    unsigned char shade = (unsigned char)((dark < peak / 4 ? dark : 0) * 255 / 31);
                    int y, x, dy, dx;

                    if (localX < contour) localX = contour;
                    if (localX + bw + contour > 48) localX = 48 - contour - bw;
                    if (localY < contour) localY = contour;
                    if (localY + bh + contour > 48) localY = 48 - contour - bh;
                    left = cellLeft + localX;
                    top = cellTop + localY;

                    for (y = -contour; y < bh + contour; y++) {
                        for (x = -contour; x < bw + contour; x++) {
                            unsigned coverage = 0;
                            for (dy = -contour; dy <= contour; dy++) {
                                for (dx = -contour; dx <= contour; dx++) {
                                    int sx = x + dx, sy = y + dy;
                                    if (sx >= 0 && sx < bw && sy >= 0 && sy < bh && bitmap[sy * bw + sx] > coverage) {
                                        coverage = bitmap[sy * bw + sx];
                                    }
                                }
                            }
                            if (top + y >= 0 && top + y < HD_FONT_H && left + x >= 0 && left + x < HD_FONT_W) {
                                unsigned char* d = s_HdFontRgba + ((top + y) * HD_FONT_W + (left + x)) * 4;
                                d[0] = d[1] = d[2] = shade;
                                d[3] = (unsigned char)coverage;
                            }
                        }
                    }
                    for (y = 0; y < bh; y++) {
                        for (x = 0; x < bw; x++) {
                            if (top + y >= 0 && top + y < HD_FONT_H && left + x >= 0 && left + x < HD_FONT_W) {
                                unsigned char* d = s_HdFontRgba + ((top + y) * HD_FONT_W + (left + x)) * 4;
                                unsigned ink = bitmap[y * bw + x];
                                unsigned back = d[3];
                                unsigned alpha = ink + (back * (255u - ink) + 127u) / 255u;
                                unsigned value = alpha ? ((unsigned)(peak * 255 / 31) * ink +
                                                          (unsigned)d[0] * back * (255u - ink) / 255u + alpha / 2u) /
                                                             alpha
                                                       : 0u;
                                d[0] = d[1] = d[2] = (unsigned char)value;
                                d[3] = (unsigned char)alpha;
                            }
                        }
                    }
                    s_HdFontSupported[slot] = 1;
                }
                stbtt_FreeBitmap(bitmap, NULL);
            }
        }
    }
    s_HdFontUploaded = 0;
}

void HostHdFontTagGlyph(void* ot, u32 ch) {
    s32 slot;
    HdFontMarker* marker;

    if (!g_Settings[SETTING_HD_FONT] || s_HdFontRgba == NULL || Psyz_VideoGetInternalResolution() < 2) {
        return;
    }
    if (!s_HdFontHandlerRegistered) {
        if (Psyz_GpuRegisterCommandHandlerIfVacant(0xF9, HdFontCommandHandler, NULL) < 0) {
            return;
        }
        s_HdFontHandlerRegistered = 1;
    }
    if (!s_HdFontUploaded) {
        if (Psyz_GpuLoadFontContext(0, s_HdFontRgba, HD_FONT_BYTES)) {
            Psyz_GpuSetFontContextEnabled(0, 1);
            s_HdFontUploaded = 1;
        } else {
            return;
        }
    }
    slot = Ff7GlyphToSlot(ch);
    if (slot < 0 || !s_HdFontSupported[slot]) {
        return;
    }
    marker = &s_HdFontMarkers[s_HdFontMarkerPos++ & (HD_FONT_MARKERS - 1)];
    setlen(marker, 1);
    marker->command = (u_long)(0xF9000000u | (u32)slot);
    AddPrim(ot, marker);
}

static char s_CrashLogPath[2048];

static void CrashSignalHandler(int sig) {
    FILE* f = fopen(s_CrashLogPath, "w");

    if (f != NULL) {
        fprintf(f, "Final Fantasy VII PC crash report\nSignal: %d\n", sig);
        fclose(f);
    }
    fprintf(stderr, "final-fantasy-vii-pc: crashed (signal %d). Report written to %s\n", sig, s_CrashLogPath);
    signal(sig, SIG_DFL);
    raise(sig);
}

void HostInstallCrashHandler(void) {
    if (getenv("PSYZ_HEADLESS") != NULL) {
        return;
    }
    snprintf(s_CrashLogPath, sizeof(s_CrashLogPath), "%scrash.log", HostUserDataDir());
    signal(SIGSEGV, CrashSignalHandler);
#ifdef SIGBUS
    signal(SIGBUS, CrashSignalHandler);
#endif
    signal(SIGABRT, CrashSignalHandler);
    signal(SIGILL, CrashSignalHandler);
}

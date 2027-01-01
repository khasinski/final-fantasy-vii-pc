#include <host/enhancements.h>
#include "settings.h"
#include <SDL3/SDL.h>
#include <psyz/gpu.h>
#include <psyz/overlay_sdl3.h>
#include <psyz/video.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#if defined(__APPLE__) || defined(__linux__)
#include <execinfo.h>
#include <unistd.h>
#endif

// PsyZ names libgpu's RECT differently inside the SDL backend.
typedef RECT PS1_RECT;
#include "../../third_party/psyz/psyz/src/platform/rasterizer.h"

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

// The swirl samples its last frame. GPU blending keeps extra precision and
// turns this feedback loop white. Use PsyZ's RGB555 rasterizer for the quads
// and upload the finished image, so widescreen framing is applied only once.
void HostDrawSwirl(OT_TYPE* ot, RECT* rect, s32 textureY, s32 first) {
    static u_long pixels[320 * 224 * sizeof(u16) / sizeof(u_long)];
    const DrawBackend* sw = &software_rasterizer;
    u_long words[PACKET_WORDS(POLY_FT4)];
    s32 i;

    if (rect->w <= 0 || rect->h <= 0 || (size_t)rect->w * rect->h > sizeof(pixels) / sizeof(u16)) {
        return;
    }
    if (first) {
        DrawSync(0);
        StoreImage(rect, pixels);
        DrawSync(0);
        sw->reset();
        sw->texture_window(0, 0, 0, 0);
        sw->area_start(rect->x, rect->y);
        sw->area_end(rect->x + rect->w - 1, rect->y + rect->h - 1);
        sw->offset(rect->x, rect->y);
        sw->load_image(rect, pixels);
    }
    sw->move_image(rect, 0, textureY);
    while (!isendprim(ot)) {
        ot = nextPrim(ot);
        if (getlen(ot) != LEN(words)) {
            continue;
        }
        // The ordering table holds packed 32-bit words. PsyZ dispatches
        // one host word per GP0 word to the rasterizer.
        for (i = 0; i < LEN(words); i++) {
            words[i] = PACKET_WORD(ot, i + 1);
        }
        sw->push_prim(words, LEN(words));
    }
    sw->store_image(rect, pixels);
    LoadImage(rect, pixels);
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

static char s_CrashLogPath[2048];

static void CrashSignalHandler(int sig) {
    FILE* f = fopen(s_CrashLogPath, "w");

    if (f != NULL) {
        fprintf(f, "Final Fantasy VII PC crash report\nSignal: %d\n", sig);
#if defined(__APPLE__) || defined(__linux__)
        {
            void* frames[64];
            int count = backtrace(frames, 64);
            fflush(f);
            backtrace_symbols_fd(frames, count, fileno(f));
        }
#endif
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

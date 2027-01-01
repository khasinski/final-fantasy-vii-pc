#include <host/engine.h>
#include <SDL3/SDL.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif

const FF7GameEngine* g_GameEngine;
static SDL_SharedObject* s_EngineLib;

#if defined(__APPLE__)
#define PLUGIN_EXT ".dylib"
#elif defined(_WIN32)
#define PLUGIN_EXT ".dll"
#else
#define PLUGIN_EXT ".so"
#endif

static void LowerCopy(char* dst, size_t dstSize, const char* src) {
    size_t i = 0;

    for (; src[i] != '\0' && i + 1 < dstSize; i++) {
        dst[i] = (char)tolower((unsigned char)src[i]);
    }
    dst[i] = '\0';
}

static s32 TryLoadFrom(const char* path) {
    SDL_SharedObject* lib = SDL_LoadObject(path);
    FF7GetGameEngineFn getEngine;

    if (lib == NULL) {
        return 0;
    }
    getEngine = (FF7GetGameEngineFn)SDL_LoadFunction(lib, "FF7GetGameEngine");
    if (getEngine == NULL) {
        SDL_UnloadObject(lib);
        return 0;
    }
    s_EngineLib = lib;
    g_GameEngine = getEngine();
    return g_GameEngine != NULL;
}

s32 HostEngineLoad(const char* version) {
    char lower[32];
    char path[2048];
    const char* base;
    const char* envDir;

    if (version == NULL || *version == '\0') {
        return 0;
    }
    if (g_GameEngine != NULL && strcmp(g_GameEngine->version, version) == 0) {
        return 1;
    }
    LowerCopy(lower, sizeof(lower), version);

    envDir = getenv("FF7_ENGINE_DIR");
    if (envDir != NULL && *envDir != '\0') {
        snprintf(path, sizeof(path), "%s/ff7_%s" PLUGIN_EXT, envDir, lower);
        if (TryLoadFrom(path)) {
            return 1;
        }
    }

#ifdef __APPLE__
    {
        char exe[2048];
        uint32_t exeSize = sizeof(exe);

        if (_NSGetExecutablePath(exe, &exeSize) == 0) {
            char* slash = strrchr(exe, '/');

            if (slash != NULL) {
                *slash = '\0';
                snprintf(path, sizeof(path), "%s/versions/ff7_%s" PLUGIN_EXT, exe, lower);
                if (TryLoadFrom(path)) {
                    return 1;
                }
            }
        }
    }
#endif

    base = SDL_GetBasePath();
    if (base != NULL && *base != '\0') {
        snprintf(path, sizeof(path), "%sversions/ff7_%s" PLUGIN_EXT, base, lower);
        if (TryLoadFrom(path)) {
            return 1;
        }
        snprintf(path, sizeof(path), "%sff7_%s" PLUGIN_EXT, base, lower);
        if (TryLoadFrom(path)) {
            return 1;
        }
    }

    snprintf(path, sizeof(path), "versions/ff7_%s" PLUGIN_EXT, lower);
    if (TryLoadFrom(path)) {
        return 1;
    }

    fprintf(stderr, "final-fantasy-vii-pc: could not load engine plugin for version %s (SDL: %s)\n", version,
            SDL_GetError());
    return 0;
}

void HostOverlayInit(void) {
    if (g_GameEngine != NULL) {
        g_GameEngine->overlayInit();
    }
}

s32 HostOverlayLoadMain(const u8* image, u32 size) {
    return g_GameEngine != NULL ? g_GameEngine->overlayLoadMain(image, size) : 0;
}

void HostOverlayLoaded(void* memory, u32 size, u32 sectors) {
    if (g_GameEngine != NULL) {
        g_GameEngine->overlayLoaded(memory, size, sectors);
    }
}

const HostModule* HostOverlayGet(u32 address) {
    return g_GameEngine != NULL ? g_GameEngine->overlayGet(address) : NULL;
}

s32 HostDiscChange(s32 number) { return g_GameEngine != NULL ? g_GameEngine->discChange(number) : 0; }

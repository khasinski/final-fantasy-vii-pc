#ifndef HOST_ENGINE_H
#define HOST_ENGINE_H

#include <common.h>
#include <host/overlay.h>

// Entry-point table exported by each version-specific game engine plugin (versions/ff7_<ver>).
typedef struct {
    const char* version;
    void (*gameMain)(void);
    void (*overlayInit)(void);
    s32 (*overlayLoadMain)(const u8* image, u32 size);
    void (*overlayLoaded)(void* memory, u32 size, u32 sectors);
    const HostModule* (*overlayGet)(u32 address);
    s32 (*unzip)(u8* src, u8* dst);
    s32 (*discChange)(s32 number);
    u8* menuColors;
    s32* worldBattleParams;
    u8* storyDisc;
} FF7GameEngine;

typedef const FF7GameEngine* (*FF7GetGameEngineFn)(void);

extern const FF7GameEngine* g_GameEngine;

// Loads the game engine plugin for `version` (e.g., "USA", "PAL", "JP", "JP_INT").
// Returns 1 on success, 0 on failure.
s32 HostEngineLoad(const char* version);

#endif

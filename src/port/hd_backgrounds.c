#include "hd_backgrounds.h"
#include "settings.h"
#include <host/enhancements.h>
#include <SDL3/SDL.h>
#include <cJSON.h>
#include <libgpu.h>
#include <psyz/gpu.h>
#include <psyz/video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define HD_BG_MARKERS 8192

typedef struct {
    OT_TYPE tag;
    u_long cmd;
    u_long keyLo;
    u_long keyHi;
} HdBgMarker;

static char s_PackDir[2048];
static int s_PackResolved;
static s32 s_LoadedFieldId = -1;
static uint64_t s_LoadedKey;
static int s_LoadedOk;
static int s_HandlerRegistered;
static HdBgMarker s_Markers[HD_BG_MARKERS];
static u32 s_MarkerPos;

static int FileExists(const char* path) {
    struct stat st;

    return path != NULL && *path != '\0' && stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

static uint64_t Fnv1a64(const char* str) {
    uint64_t h = UINT64_C(14695981039346656037);

    while (*str) {
        h = (h ^ (unsigned char)*str++) * UINT64_C(1099511628211);
    }
    return h;
}

static uint64_t FieldKey(u32 fieldId) {
    char label[32];

    snprintf(label, sizeof(label), "ff7-field-%04u", fieldId);
    return Fnv1a64(label);
}

static int HdBgCommandHandler(const u_long* words, int available, void* userdata) {
    uint64_t key;
    unsigned cell;
    (void)userdata;

    if (available < 3) {
        return -1;
    }
    cell = (unsigned)(words[0] & 0x00FFFFFFu);
    key = (uint64_t)(u32)words[1] | ((uint64_t)(u32)words[2] << 32);
    Psyz_GpuSelectSpriteAtlas(key, cell);
    return 3;
}

static void ResolvePackDir(void) {
    const char* env = getenv("FF7_HD_BACKGROUNDS");
    char activePath[2048];
    size_t size = 0;
    char* data;

    s_PackResolved = 1;
    s_PackDir[0] = '\0';
    if (env != NULL && *env != '\0') {
        snprintf(s_PackDir, sizeof(s_PackDir), "%s", env);
        return;
    }
    snprintf(activePath, sizeof(activePath), "%smods/hd-backgrounds/active.json", HostUserDataDir());
    data = SDL_LoadFile(activePath, &size);
    if (data != NULL) {
        cJSON* json = cJSON_ParseWithLength(data, size);
        if (json != NULL) {
            const cJSON* dir = cJSON_GetObjectItemCaseSensitive(json, "directory");
            if (cJSON_IsString(dir) && dir->valuestring[0] != '\0') {
                snprintf(s_PackDir, sizeof(s_PackDir), "%smods/hd-backgrounds/%s", HostUserDataDir(), dir->valuestring);
            }
            cJSON_Delete(json);
        }
        SDL_free(data);
    }
}

const char* HostHdBgPackDir(void) {
    if (!s_PackResolved) {
        ResolvePackDir();
    }
    return s_PackDir;
}

int HostHdBgHasActivePack(void) { return HostHdBgPackDir()[0] != '\0'; }

void HostHdBgSetEnabled(int enabled) {
    Psyz_GpuSetSpriteAtlasesEnabled(enabled != 0);
    if (!enabled) {
        s_LoadedFieldId = -1;
        s_LoadedOk = 0;
    }
}

void HostHdBgReload(void) {
    s_PackResolved = 0;
    s_LoadedFieldId = -1;
    s_LoadedOk = 0;
    ResolvePackDir();
}

void HostHdBgReset(void) {
    if (s_LoadedFieldId >= 0) {
        Psyz_GpuResetSpriteAtlases();
        s_LoadedFieldId = -1;
        s_LoadedOk = 0;
    }
}

void HostHdBgLoadField(u32 fieldId) {
    const char* dir;
    uint64_t key;
    char path[2300];
    int loaded = 0;

    if (!g_Settings[SETTING_HD_BACKGROUNDS] || Psyz_VideoGetInternalResolution() < 2) {
        return;
    }
    if ((s32)fieldId == s_LoadedFieldId) {
        return;
    }
    if (!s_HandlerRegistered) {
        if (Psyz_GpuRegisterCommandHandlerIfVacant(0xF8, HdBgCommandHandler, NULL) < 0) {
            return;
        }
        s_HandlerRegistered = 1;
    }
    dir = HostHdBgPackDir();
    s_LoadedFieldId = (s32)fieldId;
    s_LoadedOk = 0;
    if (dir[0] == '\0') {
        return;
    }
    Psyz_GpuResetSpriteAtlases();
    Psyz_GpuSetSpriteAtlasesEnabled(1);
    key = FieldKey(fieldId);
    snprintf(path, sizeof(path), "%s/%016llx.webp", dir, (unsigned long long)key);
    if (FileExists(path)) {
        loaded = Psyz_GpuLoadSpriteAtlas(key, path) == 1;
    }
    if (!loaded) {
        snprintf(path, sizeof(path), "%s/%016llx.png", dir, (unsigned long long)key);
        if (FileExists(path)) {
            loaded = Psyz_GpuLoadSpriteAtlas(key, path) == 1;
        }
    }
    if (loaded) {
        s_LoadedKey = key;
        s_LoadedOk = 1;
    }
}

void HostHdBgTagTile(void* ot, u32 cell) {
    HdBgMarker* marker;

    if (!g_Settings[SETTING_HD_BACKGROUNDS] || !s_LoadedOk || Psyz_VideoGetInternalResolution() < 2) {
        return;
    }
    marker = &s_Markers[s_MarkerPos++ & (HD_BG_MARKERS - 1)];
    setlen(marker, 3);
    marker->cmd = 0xF8000000u | (cell & 0x00FFFFFFu);
    marker->keyLo = (u32)(s_LoadedKey & 0xFFFFFFFFu);
    marker->keyHi = (u32)(s_LoadedKey >> 32);
    AddPrim(ot, marker);
}

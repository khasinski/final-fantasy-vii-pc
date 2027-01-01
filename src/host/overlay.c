#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <host/memory.h>
#include <host/overlay.h>

#define MAX_MODULES 400
#define WINDOW_COUNT 3

static const u32 s_WindowAddresses[WINDOW_COUNT] = {0x800A0000, 0x801B0000, 0x801D0000};
static const HostModule* s_Loaded[WINDOW_COUNT];
static u8* s_FirstData[MAX_MODULES];
static u32 s_CrcTable[256];

// The variables of a module as one block. AddressSanitizer puts gaps between them, so it must not watch here.
__attribute__((no_sanitize("address"))) static void CopyBlock(u8* dst, const u8* src, size_t size) {
    while (size--) {
        *(volatile u8*)dst++ = src != NULL ? *src++ : 0;
    }
}

static u32 GetCrc(const u8* data, u32 size) {
    u32 crc = 0xFFFFFFFF;

    while (size--) {
        crc = s_CrcTable[(crc ^ *data++) & 0xFF] ^ (crc >> 8);
    }
    return ~crc;
}

// The end of the static variables is behind a pointer: another source cannot name them.
static u8* GetBssEnd(const HostModule* module) { return *(u8* const*)module->bssEnd; }

static void CheckRange(const HostModule* module, const char* name, u8* begin, u8* end) {
    if (begin > end) {
        fprintf(stderr, "overlay %s: %s was not linked in the order of the sources\n", module->name, name);
        abort();
    }
}

#ifdef FF7_ENGINE_PLUGIN
#define OV_FN(name) Plugin##name
#else
#define OV_FN(name) Host##name
#endif

void OV_FN(OverlayInit)(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 256; i++) {
        u32 value = i;

        for (j = 0; j < 8; j++) {
            value = value & 1 ? 0xEDB88320 ^ (value >> 1) : value >> 1;
        }
        s_CrcTable[i] = value;
    }
    for (i = 0; g_HostModules[i] != NULL; i++) {
        const HostModule* module = g_HostModules[i];
        size_t size = module->dataEnd - module->dataBegin;

        CheckRange(module, "its data", module->dataBegin, module->dataEnd);
        CheckRange(module, "its static bss", module->bssBegin, GetBssEnd(module));
        CheckRange(module, "its bss", module->zeroBegin, module->zeroEnd);
        s_FirstData[i] = malloc(size + 1);
        CopyBlock(s_FirstData[i], module->dataBegin, size);
    }
}

static void FillAssets(const HostModule* module, const u8* image) {
    const HostAsset* asset;

    for (asset = module->assets; asset->data != NULL; asset++) {
        memcpy(asset->data, image + asset->offset, asset->size);
    }
}

static void Start(s32 index, const u8* image) {
    const HostModule* module = g_HostModules[index];
    const HostState* state;

    CopyBlock(module->dataBegin, s_FirstData[index], module->dataEnd - module->dataBegin);
    CopyBlock(module->bssBegin, NULL, GetBssEnd(module) - module->bssBegin);
    CopyBlock(module->zeroBegin, NULL, module->zeroEnd - module->zeroBegin);
    for (state = module->states; state->data != NULL; state++) {
        memset(state->data, 0, state->size);
    }
    FillAssets(module, image);
}

s32 OV_FN(OverlayLoadMain)(const u8* image, u32 size) {
    s32 i;
    const HostAsset* asset;

    for (i = 0; g_HostModules[i] != NULL; i++) {
        if (strcmp(g_HostModules[i]->name, "main") == 0) {
            for (asset = g_HostModules[i]->assets; asset->data != NULL; asset++) {
                if (asset->offset + asset->size > size) {
                    return 0;
                }
            }
            FillAssets(g_HostModules[i], image);
            return 1;
        }
    }
    return 0;
}

void OV_FN(OverlayLoaded)(void* memory, u32 size, u32 sectors) {
    u32 address;
    s32 window;
    s32 i;

    // Ordinary reads also arrive here. Stack and heap destinations need not
    // fit a PS1 word, and only the three fixed windows can hold overlays.
    for (window = 0; window < WINDOW_COUNT && PSX_RAM(s_WindowAddresses[window]) != memory; window++) {
    }
    if (window == WINDOW_COUNT) {
        return;
    }
    address = s_WindowAddresses[window];
    for (i = 0; g_HostModules[i] != NULL; i++) {
        const HostModule* module = g_HostModules[i];

        if (module->address != address || module->size == 0 ||
            (size ? module->size != size : (module->size + 2047) / 2048 != sectors)) {
            continue;
        }
        if (module->crc == 0 || GetCrc(memory, module->size) == module->crc) {
            if (getenv("FF7_TRACE_OVERLAYS")) {
                fprintf(stderr, "overlay %s at %08X\n", module->name, address);
            }
            Start(i, memory);
            s_Loaded[window] = module;
            return;
        }
    }
    if (size) { // an unpacked program is always one of them; other files also pass here
        fprintf(stderr, "overlay: unknown module of %u bytes at %08X\n", size, address);
        abort();
    }
}

const HostModule* OV_FN(OverlayGet)(u32 address) {
    s32 i;

    for (i = 0; i < WINDOW_COUNT; i++) {
        if (s_WindowAddresses[i] == address) {
            return s_Loaded[i];
        }
    }
    return NULL;
}

// Calls the function that the loaded module has at an address. Many effects have their start at the same one.
static void* CallEntry(const char* name, u32 address, s32 a, s32 b) {
    s32 window = address >= 0x801B0000 ? 1 : 0;
    const HostModule* module = s_Loaded[window];
    const HostEntry* entry;

    if (module != NULL) {
        for (entry = module->entries; entry->function != NULL; entry++) {
            if (entry->address == address) {
                return ((void* (*)(s32, s32))entry->function)(a, b);
            }
        }
    }
    fprintf(stderr, "overlay: %s jumps to %08X, where %s has no function\n", name, address,
            module != NULL ? module->name : "nothing");
    abort();
}

#define OVERLAY_ENTRY(name, address) \
    void* name(s32 a, s32 b) { return CallEntry(#name, address, a, b); }
#ifdef OVERLAY_ENTRIES_INC
#include OVERLAY_ENTRIES_INC
#else
#include "../overlays/entries.inc"
#endif

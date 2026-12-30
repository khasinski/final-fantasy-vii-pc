#ifndef HOST_OVERLAY_H
#define HOST_OVERLAY_H

#include <common.h>

// The PS1 has one module at a time at each of three addresses. Here all of them are in the program. Loading one from
// the disc still happens: it tells which one runs, gives its variables their first values again and fills the pictures
// and models that the sources do not contain.

typedef struct {
    u32 address;
    void* (*function)();
} HostEntry;

typedef struct {
    u32 offset; // in the file
    u32 size;
    void* data;
} HostAsset;

typedef struct {
    void* data;
    u32 size;
} HostState;

typedef struct {
    const char* name;
    u32 address;
    u32 size; // of the unpacked file
    u32 crc;
    const HostEntry* entries; // these lists end with an empty row
    const HostAsset* assets;
    const HostState* states; // variables that several sources of the module declare
    // Where the variables of its sources lie. The build links the module between two marks.
    u8* dataBegin;
    u8* dataEnd;
    u8* bssBegin;
    u8* bssEnd;
    u8* zeroBegin;
    u8* zeroEnd;
} HostModule;

extern const HostModule* const g_HostModules[]; // written by the build, ends with NULL

// Keeps the first values of all modules. Before the game starts.
void HostOverlayInit(void);
// Fills the tables of MAIN from the program on the disc.
s32 HostOverlayLoadMain(const u8* image, u32 size);
// The game has put `size` bytes at a PS1 address (0 when only the number of sectors is known). Finds the module.
void HostOverlayLoaded(void* memory, u32 size, u32 sectors);
// The module at one of the three addresses, or NULL.
const HostModule* HostOverlayGet(u32 address);

#endif

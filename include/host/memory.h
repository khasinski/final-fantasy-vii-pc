#ifndef HOST_MEMORY_H
#define HOST_MEMORY_H

#include <common.h>

// Load buffers that the game keeps at fixed addresses of the PS1. Only bytes from the disc live here. Code never runs
// from this memory, and no variable of the game has its storage in it.
extern _Alignas(16) u8 g_HostRam[0x200000];
#define PSX_RAM(address) ((void*)(g_HostRam + ((address) & 0x1FFFFF)))

// The scratchpad. Records with pointers are larger than on the PS1, so there is more room than 1 KB.
#define HOST_SCRATCHPAD_SIZE 0x2000
extern _Alignas(16) u8 g_HostScratchpad[HOST_SCRATCHPAD_SIZE];
#define PSX_SCRATCHPAD(offset) ((void*)(g_HostScratchpad + (offset)))
// The macro of the SDK, in words of 32 bits as on the PS1.
#undef getScratchAddr
#define getScratchAddr(word) ((u32*)g_HostScratchpad + (word))

// Packets are larger here than on the PS1, where a TILE_1 took 12 bytes: room for the same number of them.
#define HOST_PACKETS(size) ((size) * 3)
// The packets that the modules kept at fixed addresses. One module at a time uses it.
#define HOST_PACKET_POOL_SIZE 0x400000
extern _Alignas(16) u8 g_HostPacketPool[HOST_PACKET_POOL_SIZE];

// The arrays of effect slots of the battle hold records of many types, some with pointers. All get one size.
#define HOST_SLOT __attribute__((aligned(64)))

// A pointer in a word of 32 bits, for the files that the game relocates in place and for its records with addresses.
// Offsets can be added to it. It is the distance from g_HostRam, so every variable of the program has one: addresses
// inside of the PS1's memory keep their value there. NULL is 0. Memory from malloc or the stack has none.
u32 HostWord(const void* p);
static inline void* HostPtr(u32 word) { return word ? g_HostRam + (s32)(word - 0x80000000u) : NULL; }

// The words of a primitive after its tag. The size of the type does not tell: the pointer in the tag makes it a multiple
// of 8 bytes, so primitives with an odd number of words have one more at the end.
#define PACKET_WORDS(type)                                                                                             \
    _Generic((type*)0, LINE_F2*: 3, TILE*: 3, POLY_F4*: 5, POLY_FT3*: 7, POLY_GT3*: 9, POLY_FT4*: 9, LINE_F3*: 5,       \
        default: (sizeof(type) - sizeof(OT_TYPE)) / 4)

#endif

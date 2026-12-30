#include <stdio.h>
#include <stdlib.h>
#include <common.h>
#include <host/memory.h>
#include "battle/battle_private.h"

_Alignas(16) u8 g_HostRam[0x200000];
_Alignas(16) u8 g_HostScratchpad[HOST_SCRATCHPAD_SIZE];
_Alignas(16) u8 g_HostPacketPool[HOST_PACKET_POOL_SIZE];
_Alignas(16) u8 g_BattlePrimBuffers[2][BATTLE_PRIMS_SIZE];

u32 HostWord(const void* p) {
    intptr_t distance;

    if (p == NULL) {
        return 0;
    }
    distance = (const u8*)p - g_HostRam;
    if (distance < INT32_MIN || distance > INT32_MAX) {
        fprintf(stderr, "HostWord: %p is too far away for 32 bits\n", p);
        abort();
    }
    return (u32)distance + 0x80000000u;
}

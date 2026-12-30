#ifndef HOST_GTE_H
#define HOST_GTE_H

#include <string.h>
#include <common.h>
#include <libgte.h>
#include <libgpu.h>
#include <psyz/gte.h>

// COP2 loads, stores and moves over the register file of PsyZ. inline_c.h, gte.h and gte_ext.h build on these.

#define GTE_AT(base, offset) ((u8*)(base) + (offset))
// A byte offset of the PS1 inside a packet. Its 4 byte tag is an O_TAG here, what follows is unchanged.
#define PACKET_AT(packet, offset) ((u8*)(packet) + (offset) + ((s32)sizeof(OT_TYPE) - 4))

// Size of a packet that has `size` bytes on the PS1.
#define PACKET_SIZE(size) ((size) + ((s32)sizeof(OT_TYPE) - 4))

static inline u32 GteLoadW(const void* src) {
    u32 value;
    memcpy(&value, src, sizeof(value));
    return value;
}
static inline u32 GteLoadHu(const void* src) {
    u16 value;
    memcpy(&value, src, sizeof(value));
    return value;
}
static inline u32 GteLoadBu(const void* src) { return *(const u8*)src; }
static inline void GteStoreW(void* dst, u32 value) { memcpy(dst, &value, sizeof(value)); }
static inline void GteStoreH(void* dst, u32 value) {
    u16 half = value;
    memcpy(dst, &half, sizeof(half));
}

static inline void GteLwc2(unsigned reg, const void* src) { Psyz_GteDataWrite(reg, GteLoadW(src)); }
// A place on the screen (SXY0 to SXYP) also carries its precise projection, see psyz/gte.h.
static inline void GteSwc2(unsigned reg, void* dst) {
    if (reg - 12u <= 3u) {
        Psyz_GteStoreSxyTo(reg, dst);
    } else {
        GteStoreW(dst, Psyz_GteDataRead(reg));
    }
}

// Quotient of the MIPS div instruction, which never traps by itself.
static inline s32 MipsDiv(s32 a, s32 b) {
    if (b == 0) {
        return a < 0 ? 1 : -1;
    }
    return b == -1 ? (s32)(0u - (u32)a) : a / b;
}

#endif

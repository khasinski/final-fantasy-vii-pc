#ifndef GTE_EXT_H
#define GTE_EXT_H

#include <inline_c.h>

// Shared GTE helpers used across demos and retail where PsyQ's inline_c.h
// either lacks a register-to-register move or only provides the waiting (nop; nop;) form.

// Register moves between CPU and GTE (inline_c.h transfers most registers only through memory).
#define gte_mtc2(value, reg) Psyz_GteDataWrite(reg, (u32)(value))
#define gte_ctc2(value, reg) Psyz_GteCtrlWrite(reg, (u32)(value))
#define gte_mfc2(value, reg) ((value) = Psyz_GteDataRead(reg))
#define gte_mfc2_n(value, reg) gte_mfc2(value, reg)

// A data register from or to memory, at a constant offset from a pointer.
#define gte_lwc2(reg, base, offset) GteLwc2(reg, GTE_AT(base, offset))
#define gte_swc2(reg, base, offset) GteSwc2(reg, GTE_AT(base, offset))
// The same at an offset of the PS1 in a packet, see PACKET_AT.
#define gte_swc2_packet(reg, packet, offset) GteSwc2(reg, PACKET_AT(packet, offset))

#define gte_readotz(value) gte_mfc2_n(value, 7)
#define gte_readopz(value) gte_mfc2_n(value, 24)

// Bare (_b) GTE commands without the two leading nops of inline_c.h, used when
// the input GTE registers were already loaded earlier.
#define gte_rt_b() Psyz_GteCommand(0x0480012)
#define gte_rtps_b() Psyz_GteCommand(0x0180001)
#define gte_avsz4_b() Psyz_GteCommand(0x168002E)
#define gte_sqr0_b() Psyz_GteCommand(0x0A00428)

// Waiting forms built on the bare SDK macros of inline_c.h.
#define gte_gpf0()                                                                                 \
    gte_nop();                                                                                     \
    gte_nop();                                                                                     \
    gte_gpf0_b()
#define gte_llv1()                                                                                 \
    gte_nop();                                                                                     \
    gte_nop();                                                                                     \
    gte_llv1_b()

#endif

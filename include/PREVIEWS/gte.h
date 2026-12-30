#ifndef GTE_H
#define GTE_H

#include <gte_ext.h>

// clang-format off

// Register moves (shared definitions live in include/gte_ext.h).
#define gte_ldMAC1(src)         gte_mtc2(src, 25)
#define gte_ldMAC2(src)         gte_mtc2(src, 26)
#define gte_ldMAC3(src)         gte_mtc2(src, 27)
#define gte_rdOTZ(dst)          gte_readotz(dst)
#define gte_rdMAC0(dst)         gte_readopz(dst)
#define gte_rdMAC1(dst)         gte_mfc2_n(dst, 25)
#define gte_rdMAC2(dst)         gte_mfc2_n(dst, 26)
#define gte_rdMAC3(dst)         gte_mfc2_n(dst, 27)

// Direct stores from GTE FIFO/MAC registers (inline_c.h has no single-register store for RGB0/RGB1 or offset MAC2/3).
#define gte_stRGB0(dst)         GteSwc2(20, dst)
#define gte_stRGB1(dst)         GteSwc2(21, dst)
#define gte_stMAC2(dst, offs)   GteSwc2(26, GTE_AT(dst, offs))
#define gte_stMAC3(dst, offs)   GteSwc2(27, GTE_AT(dst, offs))

// Writes 24-bit RGB color to GTE registers IR1-3.
#define gte_LoadPackedColor(color) do {                             \
    u32 gte_color = (color);                                        \
    Psyz_GteDataWrite(9, gte_color & 0xFF);                         \
    Psyz_GteDataWrite(10, (gte_color >> 8) & 0xFF);                 \
    Psyz_GteDataWrite(11, (gte_color >> 16) & 0xFF);                \
} while (0)

#define gte_LoadMAC(r0, r1, r2) {   \
    gte_ldMAC1(r0);                 \
    gte_ldMAC2(r1);                 \
    gte_ldMAC3(r2);                 \
}
// clang-format on
#endif

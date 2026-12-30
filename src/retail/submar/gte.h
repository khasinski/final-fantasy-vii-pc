#ifndef RETAIL_SUBMAR_GTE_H
#define RETAIL_SUBMAR_GTE_H

#include <common.h>
#include <libgte.h>
#include <gte_ext.h>

// What the module needs beside the macros of the SDK (inline_c.h) and shared helpers (gte_ext.h). Each group says why
// those do not fit.

// Named GTE register moves (built on gte_mtc2/gte_ctc2/gte_mfc2/gte_mfc2_n from gte_ext.h).
#define gte_ldir(x, y, z)                                                                          \
    gte_mtc2(x, 9);                                                                                \
    gte_mtc2(y, 10);                                                                               \
    gte_mtc2(z, 11)
#define gte_readmac(x, y, z)                                                                       \
    gte_mfc2(x, 25);                                                                               \
    gte_mfc2(y, 26);                                                                               \
    gte_mfc2(z, 27)
#define gte_readmac1(value)                                                                        \
    gte_nop();                                                                                     \
    gte_mfc2_n(value, 25)
#define gte_readmac13(x, z)                                                                        \
    gte_mfc2(x, 25);                                                                               \
    gte_mfc2_n(z, 27)
#define gte_readsxy1(value) gte_mfc2_n(value, 13)
#define gte_readsxy2(value) gte_mfc2_n(value, 14)
#define gte_readsxy_b(xy0, xy1, xy2)                                                               \
    gte_mfc2(xy0, 12);                                                                             \
    gte_mfc2(xy1, 13);                                                                             \
    gte_mfc2(xy2, 14)
#define gte_readsz12(z1, z2)                                                                       \
    gte_mfc2(z1, 17);                                                                              \
    gte_mfc2_n(z2, 18)
#define gte_readsz_b(z1, z2, z3)                                                                   \
    gte_mfc2(z1, 17);                                                                              \
    gte_mfc2(z2, 18);                                                                              \
    gte_mfc2(z3, 19)
#define gte_readrgb(value) gte_mfc2_n(value, 22)
#define gte_readzeros(value) gte_mfc2_n(value, 31)
#define gte_waitzeros(value)                                                                       \
    gte_nop();                                                                                     \
    gte_nop();                                                                                     \
    gte_mfc2_n(value, 31)

#define gte_readir(x, y, z)                                                                        \
    gte_mfc2(x, 9);                                                                                \
    gte_mfc2(y, 10);                                                                               \
    gte_mfc2(z, 11)

#define gte_readflag_b(value) ((value) = Psyz_GteCtrlRead(31))

// Places on the screen into a primitive.
#define gte_stline0(line) gte_swc2_packet(12, line, 8)
#define gte_stline01(line)                                                                         \
    gte_swc2_packet(12, line, 8);                                                                  \
    gte_swc2_packet(13, line, 12)
// The second and the third place into a triangle; the first is where that of a line is.
#define gte_stpoly12(poly)                                                                         \
    gte_swc2_packet(13, poly, 16);                                                                 \
    gte_swc2_packet(14, poly, 24)

// Stores into variables rather than through pointers.
#define gte_strgb_m(dst) GteSwc2(22, &(dst))
#define gte_stsxy3_b(xy0, xy1, xy2)                                                                \
    GteSwc2(12, &(xy0));                                                                           \
    GteSwc2(13, &(xy1));                                                                           \
    GteSwc2(14, &(xy2))
#define gte_stmac(v)                                                                               \
    ((v)->vx = Psyz_GteDataRead(25), (v)->vy = Psyz_GteDataRead(26), (v)->vz = Psyz_GteDataRead(27))

// Loads of IR1 to IR3 that differ from gte_ldlvl: with 0 for Y, and with one word of a structure for all three.
#define gte_ldlvl3(v)                                                                              \
    gte_lwc2(9, v, 0);                                                                             \
    gte_lwc2(10, v, 4);                                                                            \
    gte_lwc2(11, v, 8)
#define gte_ldflat(v)                                                                              \
    gte_lwc2(9, v, 0);                                                                             \
    gte_mtc2(0, 10);                                                                               \
    gte_lwc2(11, v, 8)
#define gte_ldlight(base, offset)                                                                  \
    gte_lwc2(9, base, offset);                                                                     \
    gte_lwc2(10, base, offset);                                                                    \
    gte_lwc2(11, base, offset)

// Products of matrices: a command of the GTE, which starts the next product, or 0 after the last one.
#define GTE_NO_NEXT 0
#define GTE_RTV1 0x048E012
#define GTE_RTV2 0x0496012
#define GTE_RTV1_B GTE_RTV1
#define GTE_RTV2_B GTE_RTV2

typedef struct {
    u32 x, y, z;
} GteProduct;

// Takes the last product and starts the next one.
static inline GteProduct gte_rtproduct(u32 next) {
    GteProduct last = {Psyz_GteDataRead(9), Psyz_GteDataRead(10), Psyz_GteDataRead(11)};
    if (next) {
        Psyz_GteCommand(next);
    }
    return last;
}

// Starts the next product and puts the last one in the vector xy, z.
#define gte_rtnext(op, dxy, dz)                                                                     \
    do {                                                                                           \
        GteProduct last = gte_rtproduct(op);                                                       \
        gte_mtc2((last.x & 0xFFFF) | (last.y << 16), dxy);                                         \
        gte_mtc2(last.z & 0xFFFF, dz);                                                             \
    } while (0)

// Starts the next product and stores the last one at three places of a matrix.
#define gte_rtstore(op, mat, x_, y_, z_)                                                           \
    do {                                                                                           \
        GteProduct last = gte_rtproduct(op);                                                       \
        GteStoreH(GTE_AT(mat, x_), last.x);                                                        \
        GteStoreH(GTE_AT(mat, y_), last.y);                                                        \
        GteStoreH(GTE_AT(mat, z_), last.z);                                                        \
    } while (0)

// Starts the next product and stores the last one as a column of a matrix.
#define gte_rtcolumn(op, mat, column)                                                              \
    do {                                                                                           \
        GteProduct last = gte_rtproduct(op);                                                       \
        (mat).m[0][column] = last.x;                                                               \
        (mat).m[1][column] = last.y;                                                               \
        (mat).m[2][column] = last.z;                                                               \
    } while (0)

// Takes the place that the last product has given as the shift.
#define gte_macplace()                                                                             \
    gte_ctc2(Psyz_GteDataRead(25), 5);                                                             \
    gte_ctc2(Psyz_GteDataRead(26), 6);                                                             \
    gte_ctc2(Psyz_GteDataRead(27), 7)

// A quotient as the div instruction gives it, without a trap for 0 and overflow.
#define SUB_DIV(quotient, a, b) ((quotient) = MipsDiv(a, b))

// Shifts a square to the range of the tables of roots by the even number of its leading zeros.
// The tables start at 64, so all users subtract that. A square of 0 stays 0 and reads before the tables.
#define SUB_ROOT_PLACE(square, zeros)                                                              \
    if ((zeros) == 32) {                                                                           \
        (square) = 0;                                                                              \
    }                                                                                              \
    if ((zeros) < 24) {                                                                            \
        (square) >>= 24 - (zeros);                                                                 \
    } else {                                                                                       \
        (square) <<= (zeros) - 24;                                                                 \
    }

#endif

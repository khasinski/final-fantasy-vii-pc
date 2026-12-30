//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"

// The powers of two, with a decimal digit in every four bits. The last two have too many digits and are missing.
u16 g_SnowBitTable[16] = {
    0x0001, 0x0002, 0x0004, 0x0008, 0x0016, 0x0032, 0x0064, 0x0128,
    0x0256, 0x0512, 0x1024, 0x2048, 0x4096, 0x8192,
};

u16 SnowAddBcd(u16 lhs, u16 rhs);

// Converts a number to decimal digits of four bits each.
u16 SnowToBcd(u16 value) {
    u16 res;
    u16* tbl;

    res = 0;
    tbl = g_SnowBitTable;
    while (value != 0) {
        if (value & 1) {
            res = SnowAddBcd(res, *tbl);
        }
        value >>= 1;
        tbl++;
    }
    return res;
}

// Add four packed decimal digits. A carry past the thousands digit is discarded.
u16 SnowAddBcd(u16 lhs, u16 rhs) {
    u16 result = 0;
    u16 carry = 0;
    s16 shift;

    for (shift = 0; shift <= 12; shift += 4) {
        u16 digit = ((lhs >> shift) & 15) + ((rhs >> shift) & 15) + carry;
        if (digit >= 10) {
            digit -= 10;
            carry = 1;
        } else {
            carry = 0;
        }
        result |= digit << shift;
    }
    return result;
}

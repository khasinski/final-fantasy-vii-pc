#ifndef INLINE_O_H
#define INLINE_O_H

// The older form of the GTE macros. They do the same as those of inline_c.h, which has all but these.
#include <inline_c.h>

// The diagonal of the rotation matrix and IR1 to IR3, for the outer product.
#undef gte_ldopv1
#define gte_ldopv1(r0)                                                                             \
    do {                                                                                           \
        u8* gte_r0 = (u8*)(r0);                                                                    \
        Psyz_GteCtrlWrite(0, GteLoadW(gte_r0));                                                    \
        Psyz_GteCtrlWrite(2, GteLoadW(gte_r0 + 4));                                                \
        Psyz_GteCtrlWrite(4, GteLoadW(gte_r0 + 8));                                                \
    } while (0)
#undef gte_ldopv2
#define gte_ldopv2(r0)                                                                             \
    do {                                                                                           \
        u8* gte_r0 = (u8*)(r0);                                                                    \
        GteLwc2(11, gte_r0 + 8);                                                                   \
        GteLwc2(9, gte_r0);                                                                        \
        GteLwc2(10, gte_r0 + 4);                                                                   \
    } while (0)
#undef gte_stdp
#define gte_stdp(r0) GteSwc2(8, r0)

#endif

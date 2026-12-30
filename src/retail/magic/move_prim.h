#ifndef RETAIL_MAGIC_MOVE_PRIM_H
#define RETAIL_MAGIC_MOVE_PRIM_H

#include <common.h>
#include <libgpu.h>

// A DR_MOVE: copies a part of the video memory.
typedef struct {
    O_TAG;
    u32 code[2];
    s16 fromX;
    s16 fromY;
    RECT to;
} MagicMovePrim;

// Sets what stays the same; the places are filled in by the caller. The first word was the command that clears the texture
// cache. PsyZ needs its mark there, which says that the words of this packet have 32 bits.
#define SET_MOVE_PRIM(prim)                                                                                            \
    do {                                                                                                               \
        setlen(prim, 5);                                                                                               \
        (prim)->code[0] = PSYZ_MERGED_PRIM_NOP;                                                                        \
        (prim)->code[1] = 0x80000000;                                                                                  \
    } while (0)

#endif

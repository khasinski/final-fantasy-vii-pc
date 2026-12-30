#ifndef RETAIL_MAGIC_SINE_TABLE_H
#define RETAIL_MAGIC_SINE_TABLE_H

#include <common.h>

// Sine and cosine from a table of the overlay, not from the library.
s16 g_MagicSineTable[1025]; // a quarter of the circle with both ends

static s32 Sine(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = g_MagicSineTable[angle];
        } else {
            value = g_MagicSineTable[0x800 - angle];
        }
    } else if (angle < 0xC00) {
        value = -g_MagicSineTable[angle - 0x800];
    } else {
        value = -g_MagicSineTable[0x1000 - angle];
    }
    return value;
}

static s32 Cosine(s32 angle) {
    s32 value;

    angle &= 0xFFF;
    if (angle < 0x800) {
        if (angle < 0x400) {
            value = g_MagicSineTable[0x400 - angle];
        } else {
            value = -g_MagicSineTable[angle - 0x400];
        }
    } else if (angle < 0xC00) {
        value = -g_MagicSineTable[0xC00 - angle];
    } else {
        value = g_MagicSineTable[angle - 0xC00];
    }
    return value;
}

#endif

#ifndef WORLD_ANIMATIONS_H
#define WORLD_ANIMATIONS_H

#include "world_private.h"

// The animated textures: a part of the file with the data, which has the frames behind the list.
#define ANIMATION_WORDS 0x3800

typedef struct {
    u32 offset; // of the first frame
    u16 size;   // of one frame
    u8 frames;
    u8 duration; // of one frame, in vertical syncs
} WorldTextureAnimation;

typedef union {
    struct {
        u32 count;
        WorldTextureAnimation items[1];
    } list;
    u32 words[ANIMATION_WORDS];
} WorldTextureAnimations;

WorldTextureAnimations g_WorldTextureAnimations;

#endif

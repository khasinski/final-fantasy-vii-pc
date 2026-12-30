#ifndef RETAIL_MAGIC_SCALED_QUAD_H
#define RETAIL_MAGIC_SCALED_QUAD_H

#include <common.h>
#include <libgpu.h>

// SpriteQuad and SpriteFrame as these drawing functions read them: a halfword of flags, and each size of the quad
// together with that in the texture.
typedef struct {
    s16 flags; // enum SpriteQuadFlags in effect_data.h
    s16 pad;
    s16 x, y;
    u16 u, v;
    u16 tpage;
    u16 clut;
    u16 w; // of the quad; in the texture in the high byte
    u16 h; // the same
} ScaledQuad;

typedef struct {
    s16 pad;
    s16 quadCount;
    ScaledQuad quads[1];
} ScaledFrame;

#define FRAME(head) ((ScaledFrame*)(head))

#endif

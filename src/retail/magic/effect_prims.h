#ifndef RETAIL_MAGIC_EFFECT_PRIMS_H
#define RETAIL_MAGIC_EFFECT_PRIMS_H

// Primitives that are ready in the data: the first word and the command byte, setlen() and setcode() as constants.
// The tag of a packet at the start of its initializer: no next packet, and the length.
#define PRIM_LENGTH(words) 0, (words)
#define PRIM_POLY_F3 0x20
#define PRIM_POLY_FT3 0x24
#define PRIM_POLY_F4 0x28
#define PRIM_POLY_FT4 0x2C
#define PRIM_POLY_G3 0x30
#define PRIM_POLY_G4 0x38
#define PRIM_POLY_GT4 0x3C
#define PRIM_LINE_F2 0x40
#define PRIM_LINE_G2 0x50
#define PRIM_TILE 0x60
#define PRIM_SPRT 0x64
#define PRIM_TILE_1 0x68
#define PRIM_TRANS 0x2 // or'ed into the command: translucent

// The colour word of a POLY_FT3, a POLY_FT4 or a sprite description
#define FT3_GREY ((PRIM_POLY_FT3 << 24) | 0x808080) // the texture in its own colours
#define FT4_GREY ((PRIM_POLY_FT4 << 24) | 0x808080)
#define GT4_GREY ((PRIM_POLY_GT4 << 24) | 0x808080)
#define FT3_CODE_TRANS ((PRIM_POLY_FT3 | PRIM_TRANS) << 24) // or'ed with a level for each channel
#define FT4_CODE_TRANS ((PRIM_POLY_FT4 | PRIM_TRANS) << 24)
#define FT4_GREY_TRANS (FT4_CODE_TRANS | 0x808080)
// ... and of the ones without a texture
#define F3_CODE_TRANS ((PRIM_POLY_F3 | PRIM_TRANS) << 24)
#define G3_CODE_TRANS ((PRIM_POLY_G3 | PRIM_TRANS) << 24)
#define G4_CODE_TRANS ((PRIM_POLY_G4 | PRIM_TRANS) << 24)
#define F4_CODE_TRANS ((PRIM_POLY_F4 | PRIM_TRANS) << 24)
#define G2_CODE_TRANS ((PRIM_LINE_G2 | PRIM_TRANS) << 24)

// A colour, a corner or a pair of texture coordinates as one word
#define PRIM_WORD(field) (*(u32*)&(field))
#define PRIM_HALF(field) (*(u16*)&(field))
#define UV(u, v) ((v) << 8 | (u)) // for PRIM_HALF

// Flags of RotTransPers and its like: a depth is out of range or the division overflowed, the point is behind or too
// close to the camera.
#define GTE_CLIP_FLAGS 0x60000

#endif

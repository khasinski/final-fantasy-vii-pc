#ifndef RETAIL_SNOW_PRIMS_H
#define RETAIL_SNOW_PRIMS_H

#include <common.h>
#include <libgpu.h>

// Primitives written a word at a time.
typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ u32 xy;
    /* 0x0C */ u32 wh;
} SnowRect;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ u32 xy;
    /* 0x0C */ u32 uvClut;
    /* 0x10 */ u32 wh;
} SnowSprite;

typedef struct {
    u32 colorCode; // only the code of the first one counts
    u32 xy;
} SnowShadedPoint;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ SnowShadedPoint points[3];
} SnowShadedTriangle;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ SnowShadedPoint points[4];
} SnowGradient;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ struct {
        u32 xy;
        u32 uv; // with the CLUT in the first one and the texture page in the second
    } points[3];
} SnowTexturedTriangle;

typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 mode;
} SnowDrawMode;

DR_MODE g_SnowHudMode;

#define SNOW_SET_TAG(prim, words) setlen(prim, words)
#define SNOW_PAIR(x, y) (((y) << 16) | (u16)(x))

// These types of the graphics chip have the bits for mixing and dithering elsewhere in the texture page.
#define SNOW_OLD_GRAPHICS() (GetGraphType() == 1 || GetGraphType() == 2)

// The whole screen. Its middle is the origin.
#define SNOW_SCREEN_XY SNOW_PAIR(-160, -120)
#define SNOW_SCREEN_WH SNOW_PAIR(320, 240)

#define SNOW_SEMI_TRANS 0x02000000 // in the code of a primitive

// Codes in the upper byte of the color of a rectangle.
#define SNOW_CODE_TILE_RAW 0x61000000
#define SNOW_CODE_TILE_SEMI_TRANS 0x62000000
#define SNOW_CODE_SPRITE 0x64000000 // its color shades the texture
#define SNOW_SPRITE_RAW 0x65000000

#endif

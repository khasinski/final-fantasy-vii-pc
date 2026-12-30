//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// The instruments around the picture. SubInitHud adds the texture pages, the palettes and the links, SubUpdateHud
// moves the hands and sets the digits.

// Tags: a primitive that SubInitHud links to the next one, and one that ends a list.
#define LINKED 0, SUB_LENGTH(SPRT)
#define LINKED_MODE 0, 2
#define SINGLE SUB_LAST_TAG(SPRT)
#define SINGLE_MODE SUB_LIST_END, 2

// The commands of the shaded bar, of the two beams and of the rectangle that makes the picture red. All are half
// transparent.
#define BAR_CODE (SUB_CODE_POLY_G4 >> 24)
#define BEAM_CODE (0x3C | SUB_SEMI_TRANS)
#define TINT_CODE (0x60 | SUB_SEMI_TRANS)

#define OPAQUE 0x80, 0x80, 0x80, SUB_SPRITE_CODE
#define BRIGHT 0x80, 0x80, 0x80, SUB_SPRITE_CODE | SUB_SEMI_TRANS
#define TITLE 0x70, 0x70, 0x70, SUB_SPRITE_CODE | SUB_SEMI_TRANS
#define RED 0x80, 0x50, 0x50, SUB_SPRITE_CODE | SUB_SEMI_TRANS
#define LIT 0x80, 0xFF, 0x80, SUB_SPRITE_CODE | SUB_SEMI_TRANS
#define NEEDLE 0xA0, 0xC0, 0xC0, SUB_SPRITE_CODE | SUB_SEMI_TRANS

#define MODE(tag) {tag, {0, 0}}
#define SPRITE(tag, color, x, y, u, v, w, h) {tag, color, x, y, u, v, 0, w, h}

// The warnings: the sea floor, mines, enemies that the sonar has found and torpedoes that come.
SubModeSprite g_SubAlertSprites[4] = {
    {
        MODE(SINGLE_MODE),
#if defined(RETAIL_PAL_FR)
        SPRITE(LINKED, RED, -106, -115, 0x00, 0xD0, 54, 13),
#elif defined(RETAIL_PAL_DE)
        SPRITE(LINKED, RED, -106, -115, 0x00, 0xD0, 65, 13),
#elif defined(SUB_SPANISH)
        SPRITE(LINKED, RED, -106, -115, 0x00, 0xD0, 71, 13),
#else
        SPRITE(LINKED, RED, -106, -115, 0x00, 0xD0, 62, 13),
#endif
    },
    {
        MODE(SINGLE_MODE),
        SPRITE(LINKED, TITLE, 72, -115, 0x00, 0xC0, 34, 13),
    },
    {
        MODE(SINGLE_MODE),
#if defined(RETAIL_PAL_FR)
        SPRITE(LINKED, TITLE, -33, -113, 0x00, 0xE0, 63, 13),
#elif defined(RETAIL_PAL_DE)
        SPRITE(LINKED, TITLE, -30, -113, 0x00, 0xE0, 60, 13),
#elif defined(SUB_SPANISH)
        SPRITE(LINKED, TITLE, -24, -113, 0x00, 0xE0, 47, 13),
#else
        SPRITE(LINKED, TITLE, -31, -113, 0x00, 0xE0, 62, 13),
#endif
    },
    {
        MODE(SINGLE_MODE),
#if defined(RETAIL_PAL_FR) || defined(SUB_SPANISH)
        SPRITE(LINKED, BRIGHT, -28, -99, 0x40, 0xE0, 54, 13),
#else
        SPRITE(LINKED, BRIGHT, -28, -99, 0x40, 0xE0, 55, 13),
#endif
    },
};

SubGauge g_SubDepthGauge = {
    MODE(LINKED_MODE),
#if defined(RETAIL_PAL_FR)
    SPRITE(LINKED, TITLE, -149, -127, 0x80, 0xE0, 48, 9),
#elif defined(RETAIL_PAL_DE)
    SPRITE(LINKED, TITLE, -118, -127, 0x80, 0xA8, 25, 9),
#elif defined(SUB_SPANISH)
    SPRITE(LINKED, TITLE, -150, -127, 0x80, 0xE0, 50, 9),
#else
    SPRITE(LINKED, TITLE, -128, -127, 0xB0, 0x00, 27, 9),
#endif
    MODE(LINKED_MODE),
    {
        SPRITE(LINKED, BRIGHT, -119, -112, 0xB0, 0x20, 10, 5),
        SPRITE(LINKED, BRIGHT, -109, -110, 0xB0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, -109, -78, 0xB8, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, -109, -46, 0xC0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, -109, -14, 0xC8, 0x40, 2, 24),
        SPRITE(LINKED, BRIGHT, -127, -46, 0xB0, 0x28, 18, 5),
        SPRITE(LINKED, BRIGHT, -130, 8, 0xB0, 0x30, 23, 16),
    },
};

SubGauge g_SubSpeedGauge = {
    MODE(LINKED_MODE),
#if defined(RETAIL_PAL_FR)
    SPRITE(LINKED, TITLE, 100, -127, 0xC0, 0xE0, 35, 9),
#elif defined(RETAIL_PAL_DE)
    SPRITE(LINKED, TITLE, 92, -127, 0xC0, 0xE0, 64, 9),
#elif defined(SUB_SPANISH)
    SPRITE(LINKED, TITLE, 100, -127, 0xC0, 0xE0, 43, 9),
#else
    SPRITE(LINKED, TITLE, 100, -127, 0xD0, 0x00, 27, 9),
#endif
    MODE(LINKED_MODE),
    {
#if defined(RETAIL_PAL_FR)
        SPRITE(LINKED, BRIGHT, 110, -112, 0xD0, 0x20, 29, 5),
#elif defined(RETAIL_PAL_DE)
        SPRITE(LINKED, BRIGHT, 110, -114, 0xD0, 0x1E, 42, 7),
#elif defined(SUB_SPANISH)
        SPRITE(LINKED, BRIGHT, 110, -112, 0xD0, 0x20, 39, 5),
#else
        SPRITE(LINKED, BRIGHT, 110, -112, 0xD0, 0x20, 36, 5),
#endif
        SPRITE(LINKED, BRIGHT, 108, -110, 0xD0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, 108, -78, 0xD0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, 108, -46, 0xD0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, 108, -14, 0xD0, 0x40, 2, 32),
        SPRITE(LINKED, BRIGHT, 110, -48, 0xD0, 0x28, 22, 5),
#if defined(RETAIL_PAL_FR)
        SPRITE(LINKED, BRIGHT, 108, 14, 0xD0, 0x2E, 32, 7),
#elif defined(RETAIL_PAL_DE)
        SPRITE(LINKED, BRIGHT, 108, 14, 0xD0, 0x2E, 44, 7),
#elif defined(SUB_SPANISH)
        SPRITE(LINKED, BRIGHT, 108, 14, 0xD0, 0x2E, 26, 7),
#else
        SPRITE(LINKED, BRIGHT, 108, 16, 0xD0, 0x30, 42, 5),
#endif
    },
};

// How far the nose points up or down: the title, the two halves of the scale and the pointer.
SPRT g_SubPitchGauge[4] = {
#if defined(RETAIL_PAL_FR)
    SPRITE(LINKED, BRIGHT, -104, -46, 0xD8, 0x10, 36, 5),
#elif defined(RETAIL_PAL_DE)
    SPRITE(LINKED, BRIGHT, -104, -46, 0xD8, 0x10, 28, 5),
#elif defined(SUB_SPANISH)
    SPRITE(LINKED, BRIGHT, -104, -46, 0xD8, 0x10, 37, 5),
#else
    SPRITE(LINKED, BRIGHT, -104, -46, 0xD8, 0x10, 22, 5),
#endif
    SPRITE(LINKED, BRIGHT, -106, -76, 0xD0, 0x40, 2, 32),
    SPRITE(LINKED, BRIGHT, -106, -44, 0xD0, 0x40, 2, 33),
    SPRITE(LINKED, NEEDLE, -104, -48, 0xB0, 0x11, 5, 9),
};

SubReadout g_SubDepthReadout = {
    SPRITE(LINKED, OPAQUE, -139, -115, 0xB6, 0x10, 30, 11),
    {
        SPRITE(LINKED, BRIGHT, -135, -112, 0xC8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, -131, -112, 0xC8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, -127, -112, 0xC8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, -123, -112, 0xC8, 0x38, 4, 5),
    },
};

SubReadout g_SubSpeedReadout = {
    SPRITE(LINKED, OPAQUE, 110, -51, 0xB0, 0x10, 29, 11),
    {
        SPRITE(LINKED, BRIGHT, 120, -48, 0xF8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, 124, -48, 0xC8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, 128, -48, 0xC8, 0x38, 4, 5),
        SPRITE(LINKED, BRIGHT, 132, -48, 0xC8, 0x38, 4, 5),
    },
};

// The band of the compass in two parts, as the texture ends between north-east and east, and the frame.
SPRT g_SubCompass[3] = {
    SPRITE(LINKED, OPAQUE, -62, -127, 0x00, 0xF1, 0, 9),
    SPRITE(LINKED, OPAQUE, -62, -127, 0x00, 0xF1, 0, 9),
    SPRITE(LINKED, BRIGHT, -63, -128, 0x00, 0x00, 127, 13),
};

// Red at the left end and green at the right end of a whole hull.
SubHullBar g_SubHullBar = {
    MODE(LINKED_MODE),
    {PACKET_TAG(SUB_LENGTH(POLY_G4)),
     0xFF, 0x00, 0x00, BAR_CODE, -63, 67,
     0x00, 0xFF, 0x00, 0, 64, 67,
     0xFF, 0x00, 0x00, 0, -63, 78,
     0x00, 0xFF, 0x00, 0, 64, 78},
    MODE(LINKED_MODE),
    SPRITE(SINGLE, BRIGHT, -65, 65, 0x00, 0x10, 131, 15),
};

// The six pictures under the beam of the right dial, one after another.
#define TEXEL(u, v) ((u) | (v) << 8)
u16 g_SubRadarTexture[6] = {
    TEXEL(0x00, 0x6A), TEXEL(0x00, 0x84), TEXEL(0x00, 0x9E), TEXEL(0x30, 0x6A), TEXEL(0x30, 0x84), TEXEL(0x30, 0x9E),
};

// The dials: two pictures, the beam, which goes from dark to bright, and the label.
SubDial g_SubRightDial = {
    {
        SPRITE(SINGLE, BRIGHT, 84, 33, 0x60, 0x20, 43, 43),
        SPRITE(SINGLE, BRIGHT, 82, 31, 0x30, 0x20, 47, 49),
    },
    {SUB_LAST_TAG(POLY_GT4),
     0x00, 0x40, 0x00, BEAM_CODE, 82, 41, 0x00, 0x6A, 0,
     0x40, 0xFF, 0x00, 0, 90, 41, 0x08, 0x6A, 0,
     0x00, 0x40, 0x00, 0, 82, 67, 0x00, 0x84, 0,
     0x40, 0xFF, 0x00, 0, 90, 67, 0x08, 0x84, 0},
    {0}, // it has no label
};

SubDial g_SubLeftDial = {
    {
        SPRITE(SINGLE, BRIGHT, -125, 33, 0x60, 0x20, 43, 43),
        SPRITE(SINGLE, BRIGHT, -127, 31, 0x00, 0x20, 47, 48),
    },
    {SUB_LAST_TAG(POLY_GT4),
     0x40, 0x40, 0x00, BEAM_CODE, -127, 35, 0x70, 0x64, 0,
     0xFF, 0xFF, 0x00, 0, -123, 35, 0x74, 0x64, 0,
     0x40, 0x40, 0x00, 0, -127, 60, 0x70, 0x7D, 0,
     0xFF, 0xFF, 0x00, 0, -123, 60, 0x74, 0x7D, 0},
    SPRITE(SINGLE, OPAQUE, -127, 65, 0xD8, 0x40, 28, 15),
};

SPRT g_SubLeftLamp[2] = {
    SPRITE(SINGLE, BRIGHT, -146, 59, 0x40, 0x50, 14, 13),
    SPRITE(SINGLE, OPAQUE, -146, 59, 0x50, 0x50, 14, 13),
};

SPRT g_SubRightSignal[2] = {
    SPRITE(SINGLE, BRIGHT, 130, 32, 0x00, 0x50, 23, 23),
    SPRITE(SINGLE, LIT, 130, 32, 0x90, 0x00, 23, 23),
};

SPRT g_SubLeftSignal[2] = {
    SPRITE(SINGLE, BRIGHT, -153, 32, 0x20, 0x50, 21, 21),
    SPRITE(SINGLE, LIT, -153, 33, 0x60, 0x81, 20, 16),
};

// The rims of the four tubes, then the lights in them.
SPRT g_SubTubeLamps[SUB_TUBES * 2] = {
    SPRITE(SINGLE, BRIGHT, 60, 36, 0x80, 0x00, 12, 12),
    SPRITE(SINGLE, BRIGHT, -72, 36, 0x80, 0x00, 12, 12),
    SPRITE(SINGLE, BRIGHT, 47, 47, 0x80, 0x00, 12, 12),
    SPRITE(SINGLE, BRIGHT, -59, 47, 0x80, 0x00, 12, 12),
    SPRITE(SINGLE, OPAQUE, 62, 38, 0x88, 0x10, 8, 8),
    SPRITE(SINGLE, OPAQUE, -70, 38, 0x88, 0x10, 8, 8),
    SPRITE(SINGLE, OPAQUE, 49, 49, 0x88, 0x10, 8, 8),
    SPRITE(SINGLE, OPAQUE, -57, 49, 0x88, 0x10, 8, 8),
};

// The buttons, a picture of the texture.
SPRT g_SubHelp = SPRITE(SINGLE, BRIGHT, -64, -86, 0x00, 0x60, 128, 60);

DR_MODE g_SubTextMode = MODE(SINGLE_MODE);

// SubMain raises the red while the last messages stand.
SubTint g_SubRedTint = {
    MODE(LINKED_MODE),
    {SUB_LAST_TAG(TILE), 0, 0, 0, TINT_CODE, -SUB_CENTER_X, -136, SUB_SCREEN_W, SUB_SCREEN_H},
};

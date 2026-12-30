#ifndef RETAIL_SUBMAR_SEA_H
#define RETAIL_SUBMAR_SEA_H

#include "submar.h"
#include "gte.h"

// The sea floor is a net of lines, and the squares near viewPos of the player are filled.

// A corner of the net. The GTE loads x to pad as an SVECTOR.
typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 pad;
    /* 0x8 */ u32 color;
} SeaPoint;

// The scratchpad while the net is drawn.
typedef struct {
    /* 0x000 */ s16 x0; // the squares that are filled
    /* 0x002 */ s16 x1;
    /* 0x004 */ s16 z0;
    /* 0x006 */ s16 z1;
    /* 0x008 */ u32 lineColor;
    /* 0x00C */ u32 code;
    /* 0x010 */ s32 flag;
    /* 0x014 */ s32 pad14[3]; // no version uses the fields named pad
    /* 0x020 */ s32 xy[3];
    /* 0x02C */ s32 pad2C[5];
    /* 0x040 */ OT_TYPE* ot;
    /* 0x044 */ POLY_G3* poly;
    /* 0x048 */ LINE_F3* line;
    /* 0x04C */ s32 otz;
    /* 0x050 */ s32 maxX; // from here to level, corner and corners: only in JP, for SubSeaSplit
    /* 0x054 */ s32 minX;
    /* 0x058 */ s32 maxY;
    /* 0x05C */ s32 minY;
    /* 0x060 */ s32 maxLevel;
    /* 0x064 */ s32 level;
    /* 0x068 */ s32 near;                        // half the distance of the picture; what is nearer cannot be projected
    /* 0x06C */ SeaPoint* corner;                // the first of the triangle that is split next
    /* 0x070 */ u32 colors[SUB_DEPTH_STEPS + 1]; // by the depth
    /* 0x0B4 */ SeaPoint points[4];
    /* 0x0E4 */ SeaPoint corners[12];
    /* 0x174 */ u16 depths[SUB_MAP_SIDE]; // of the row before
    /* 0x1F4 */ u32 cut;                  // a bit for each point that is too near; from here on not in JP
    /* 0x1F8 */ s32 depth[3];             // of the points in the order of the cutting
    /* 0x204 */ s32 part;
    /* 0x208 */ s32 pad208;
    /* 0x20C */ u32 mixed[2];
    /* 0x214 */ u32 edgeColor;
} SeaWork;

#define SEA_WORK ((SeaWork*)PSX_SCRATCHPAD(0x000))

extern u32 g_SubSeaLineColor;
#ifdef RETAIL_JP
#define SUB_SEA_POLYS 3756
#else
#define SUB_SEA_POLYS 1740
#endif
POLY_G3 g_SubSeaPolys[2][SUB_SEA_POLYS];
LINE_F3 g_SubSeaLines[2][SUB_MAP_CELLS];
extern s32 g_SubSeaPolyCount;
extern u32 g_SubSeaColors[SUB_DEPTH_STEPS + 1]; // by the depth
extern s32 g_SubSeaLineBytes;
#ifdef RETAIL_JP
extern s32 g_SubSeaMaxLevel;
#endif

#ifdef RETAIL_JP
void SubSeaSplit(void);
#else
void SubSeaTriangle(SeaPoint* p0, SeaPoint* p1, SeaPoint* p2);
void SubSeaCutTwo(SeaPoint* in, SeaPoint* out0, SeaPoint* out1);
void SubSeaCutOne(SeaPoint* out, SeaPoint* in0, SeaPoint* in1);
#endif

// Adds a triangle to the entry of its depth. As the loops of these two macros raise the weight of their variables, they
// decide about the registers; SubSeaTriangle differs with inline functions in their place.
#define ADD_POLY(entry, poly)                                                                      \
    do {                                                                                           \
        SUB_LINK(entry, poly, POLY_G3);                                                            \
        (poly)++;                                                                                  \
        work->poly = (poly);                                                                       \
    } while (0)

// Raises "far", the first of three depths, to the largest of them.
#define MAX_DEPTH(far, z1, z2)                                                                     \
    do {                                                                                           \
        if (far < z1) {                                                                            \
            far = z1;                                                                              \
        }                                                                                          \
        if (far < z2) {                                                                            \
            far = z2;                                                                              \
        }                                                                                          \
    } while (0)

#endif

#ifndef RETAIL_MAGIC_WRAP_CYLINDER_H
#define RETAIL_MAGIC_WRAP_CYLINDER_H

#include <common.h>
#include <libgte.h>
#include "spad_stack.h"

// A ModelFaceFT4 whose texture coordinates are set one by one
typedef struct {
    u16 v[4]; // byte offsets into the vertex list
    u8 u0, v0;
    u16 clut;
    u8 u1, v1;
    u8 u2, v2;
    u8 u3, v3;
    u8 grey;
    u8 attr;
} WrapFace;

typedef struct {
    s32 count;
    WrapFace faces[1];
} WrapFaceList;

typedef struct {
    s16 angle;
    u8 face;
    u8 upper; // the row of the quad, not read
} WrapEntry;

typedef struct {
    s32* model; // byte size of the vertices, vertices, then the faces
    OT_TYPE* ot;
    s32 shift;
    void* prim;
    s32 tpage; // the texture page of the model, in the upper half. Only written.
    u8 pad14[0x9C - 0x14];
    VECTOR forward;
    VECTOR direction;
    VECTOR axis;
} WrapWork;

#define WRAP_WORK ((WrapWork*)PSX_SCRATCHPAD(0x000))

// An entry is swapped as one word.
#define ENTRY_WORD(entry) (*(s32*)&(entry))
#define WRAP_FACES 24 // in a row

void* MagicWrapFaces(WrapWork* work, u8* vertices, WrapFaceList* list);
void* MagicWrapPillar(WrapWork* work);

#endif

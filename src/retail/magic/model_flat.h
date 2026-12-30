#ifndef MAGIC_MODEL_FLAT_H
#define MAGIC_MODEL_FLAT_H

#include "model_prims.h"

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otLen;
    void* prim;
    u32 tpage; // in the upper half
    s32 opz;
    s32 pad18;
    s32 otz;
    s32 pad20;
    s32 faces; // looked at so far; nothing reads it
    SVECTOR vertices[4];
} ModelFlatWork;

#define MODEL_FLAT_WORK ((ModelFlatWork*)PSX_SCRATCHPAD(0x000))

void* MagicAddFlatModel(ModelFlatWork* work);

#endif

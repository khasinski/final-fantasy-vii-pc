//! PSYQ=3.3 CC1=2.6.3

#include "wrap_cylinder.h"
#include "model_prims.h"

// Lays the texture around the pillar with MagicWrapFaces, whose stack is in the scratchpad. Nothing is drawn here.
void* MagicWrapPillar(WrapWork* work) {
    u8* vertices = MODEL_POOL(work->model);
    s32* faces = (s32*)(vertices + *work->model);

    work->tpage = *faces & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    MagicWrapFaces(work, vertices, (WrapFaceList*)(faces + 1));
    ResetSpadStack();
    return work->prim;
}

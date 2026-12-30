//! PSYQ=3.3 CC1=2.6.3

#include "glow_quads.h"
#include "model_prims.h"
#include "spad_stack.h"

// Draws a model made only of glowing quads.
void* MagicAddGlowModel(GlowWork* work, s32 fade) {
    u8* vertices = MODEL_POOL(work->model);
    s32* faces = (s32*)(vertices + *work->model);

    work->tpage = *faces & 0xFFFF0000;
    SetSpadStack(SPAD_STACK);
    MagicAddGlowQuads(work, vertices, (GlowFaceList*)(faces + 3), fade);
    ResetSpadStack();
    return work->prim;
}

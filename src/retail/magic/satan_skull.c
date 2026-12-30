//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"
#include "draw_model.h"
#include "satan_ground.h"
#include "vertex_morph.h"

void MagicCopySkullVerts(SVECTOR* src) {
    s32 i;

    for (i = 0; i < SKULL_VERTICES; i++) {
        g_MagicSkullVerts[i] = src[i];
    }
}

void MagicDiffSkullVerts(SVECTOR* a, SVECTOR* b, SVECTOR* out) { GetShapeChange(a, b, out, SKULL_VERTICES); }

// Not used: the scene calls MagicAddGround itself.
void MagicDrawSkull(void) {
    ModelRenderDesc* desc = SCRATCH_MODEL;

    SET_MODEL_DESC(desc, g_MagicSkullModel, MODEL_DEPTH_CUE, 0, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
}

// Not used either. "depth" is how far the colours go to the far colour.
void MagicDrawSkullFaded(GroundWork* work, s32 depth) {
    work->model = g_MagicSkullModel;
    work->otLen = 12;
    work->flags = 0;
    work->ot = g_CurrentDb->ot;
    work->prim = g_MagicPrimBuffer;
    g_MagicPrimBuffer = MagicAddGround(work, depth);
}

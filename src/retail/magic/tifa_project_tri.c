//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"
#include <inline_c.h>

// Three points to the screen, with the matrix that is set. The depth is that of the last one.
void MagicProjectTri(TifaDrawCtx* ctx, SVECTOR* v0, SVECTOR* v1, SVECTOR* v2) {
    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stsxy3(&ctx->sxy0, &ctx->sxy1, &ctx->sxy2);
    gte_stszotz(&ctx->otz);
}

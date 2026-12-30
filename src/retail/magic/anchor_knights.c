//! PSYQ=3.3 CC1=2.6.3

#include "knights.h"

// The camera script also passes `scene`, which only the version in anchor.c uses.
void MagicGetCameraAnchor(s32 actor, s32 part, MATRIX* scene, SVECTOR* pos) {
    MATRIX inverse; // left over from anchor.c, which turns the point into the space of the scene

    if (part != -1) {
        MagicGetKnightPart(&g_MagicKnightModels[actor].bones[part].m, pos);
    } else {
        pos->vx = g_MagicKnightModels[actor].scenePos.vx;
        pos->vy = g_MagicKnightModels[actor].scenePos.vy;
        pos->vz = g_MagicKnightModels[actor].scenePos.vz;
    }
}

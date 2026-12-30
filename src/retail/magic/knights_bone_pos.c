//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

// Where a bone of a unit is in the scene, without the camera.
void MagicGetBoneLocalPos(s32 actor, s32 bone, SVECTOR* out) {
    MATRIX inv;

    out->vx = g_BattleModels[actor].bones[bone].m.t[0] - g_MagicView.t[0];
    out->vy = g_BattleModels[actor].bones[bone].m.t[1] - g_MagicView.t[1];
    out->vz = g_BattleModels[actor].bones[bone].m.t[2] - g_MagicView.t[2];
    TransposeMatrix(&g_MagicView, &inv);
    ApplyMatrixSV(&inv, out, out);
}

// The same for a bone of a knight.
void MagicGetKnightPart(MATRIX* bone, SVECTOR* pos) {
    MATRIX inv;

    pos->vx = bone->t[0] - g_MagicView.t[0];
    pos->vy = bone->t[1] - g_MagicView.t[1];
    pos->vz = bone->t[2] - g_MagicView.t[2];
    TransposeMatrix(&g_MagicView, &inv);
    ApplyMatrixSV(&inv, pos, pos);
}

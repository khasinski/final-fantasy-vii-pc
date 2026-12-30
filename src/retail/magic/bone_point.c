//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "geometry.h"

// From the space of a bone, which holds the view, to the battle's.
void MagicGetBonePoint(MATRIX* bone, SVECTOR* point, SVECTOR* out) {
    SVECTOR offset;
    MATRIX inverseView;
    MATRIX matrix;

    offset.vx = bone->t[0] - g_BattleWorldView.m.t[0];
    offset.vy = bone->t[1] - g_BattleWorldView.m.t[1];
    offset.vz = bone->t[2] - g_BattleWorldView.m.t[2];
    TransposeMatrix(&g_BattleWorldView.m, &inverseView);
    ApplyMatrixSV(&inverseView, &offset, &offset);
    MulMatrix0(&inverseView, bone, &matrix);
    ApplyMatrixSV(&matrix, point, out);
    out->vx += offset.vx;
    out->vy += offset.vy;
    out->vz += offset.vz;
}

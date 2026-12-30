//! PSYQ=3.3 CC1=2.6.3

#include "camera.h"

// The place of a bone of an actor, or of the actor itself when `part` is -1, in the space of the scene.
void MagicGetCameraAnchor(s32 actor, s32 part, MATRIX* scene, SVECTOR* pos) {
    MATRIX inverse;

    if (part != -1) {
        BattleGetPartPosition(actor, part, pos);
    } else {
        pos->vx = g_BattleModels[actor].rootTrans.vx;
        pos->vy = g_BattleModels[actor].rootTrans.vy;
        pos->vz = g_BattleModels[actor].rootTrans.vz;
    }
    pos->vx -= scene->t[0];
    pos->vy -= scene->t[1];
    pos->vz -= scene->t[2];
    TransposeMatrix(scene, &inverse);
    ApplyMatrixSV(&inverse, pos, pos);
}

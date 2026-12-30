//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Every bone of a unit.
void* MagicAddUnitPrims(s32 actor, OT_TYPE* ot, s32 shift, void* prim) {
    ModelRenderDesc desc;
    BattleModel* model = &g_BattleModels[actor];
    MATRIX* matrix;
    s32 i;

    if (model->specialFlags & BATTLE_MODEL_LOADED) {
        for (i = 0; i < model->numBones; i++) {
            if (model->boneModels[i] != NULL) {
                matrix = &model->bones[i].m;
                SetRotMatrix(matrix);
                SetTransMatrix(matrix);
                desc.model = model->boneModels[i];
                desc.flags = model->boneFlags[i] | MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
                desc.uvOffset = g_BattleActorStates[actor].textureOffset;
                desc.color = 0;
                desc.tpage = BLEND_ADD;
                desc.clut = model->clutOffset;
                prim = BattleModelAddPrims(&desc, ot, shift, prim);
            }
        }
    }
    return prim;
}

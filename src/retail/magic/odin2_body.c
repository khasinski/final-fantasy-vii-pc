//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"
#include "model_prims.h"

#define PICTURE_OT_SIZE 0x1000

extern TILE g_MagicPictureClear;
extern SVECTOR g_MagicPictureCenter;
OT_TYPE g_MagicPictureOt[PICTURE_OT_SIZE];
u16 g_MagicPictureOffset[2];
DR_OFFSET g_MagicPictureDrawOffset;
DR_AREA g_MagicPictureArea;
DR_ENV g_MagicPictureEnv; // back to the screen

// The models of all bones of a unit, into the given list.
void* MagicAddUnitPrims(s32 actor, OT_TYPE* ot, s32 shift, void* prim) {
    ModelRenderDesc desc;
    BattleModel* model = &g_BattleModels[actor];
    MATRIX* matrix;
    s32 i;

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
            prim = MagicAddModelPrims(&desc, ot, shift, prim);
        }
    }
    return prim;
}

// Draws a unit into the middle of a part of the video memory, and gives its place on the screen.
void MagicDrawUnitPicture(s32 actor, RECT* rect, SVECTOR* place) {
    s32 offsetX;
    s32 offsetY;
    s32 p;
    s32 flag;
    MATRIX* matrix;

    ClearOTagR(g_MagicPictureOt, PICTURE_OT_SIZE);
    g_MagicPictureClear.w = rect->w;
    g_MagicPictureClear.h = rect->h;
    AddPrim(&g_MagicPictureOt[PICTURE_OT_SIZE - 2], &g_MagicPictureClear);
    SetDrawArea(&g_MagicPictureArea, rect);
    AddPrim(&g_MagicPictureOt[PICTURE_OT_SIZE - 2], &g_MagicPictureArea);
    g_MagicPictureOffset[0] = rect->x;
    g_MagicPictureOffset[1] = rect->y;
    SetDrawOffset(&g_MagicPictureDrawOffset, g_MagicPictureOffset);
    AddPrim(&g_MagicPictureOt[PICTURE_OT_SIZE - 2], &g_MagicPictureDrawOffset);
    ReadGeomOffset(&offsetX, &offsetY);
    matrix = &g_BattleModels[actor].bones[FIRST_BONE(actor)].m;
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    place->vz = RotTransPers(&g_MagicPictureCenter, (s32*)&place->vx, &p, &flag);
    SetGeomOffset(rect->w / 2 - (place->vx - offsetX), rect->h / 2 - (place->vy - offsetY));
    g_BattlePrim = MagicAddUnitPrims(actor, g_MagicPictureOt, 12, g_BattlePrim);
    SetGeomOffset(offsetX, offsetY);
    SetDrawEnv(&g_MagicPictureEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_MagicPictureOt[1], &g_MagicPictureEnv);
    AddPrims(&g_CurrentDb->otFront[1], &g_MagicPictureOt[PICTURE_OT_SIZE - 1], g_MagicPictureOt);
}

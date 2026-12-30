//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

typedef struct {
    SVECTOR rot;
    VECTOR scale;
    MATRIX body;
    MATRIX m;
} KnightModelWork;

extern ModelRenderDesc g_MagicKnightRender;
extern KnightModelWork* g_MagicKnightWork;

void MagicDrawKnight(KnightModel* knight) {
    KnightEffect* spark;
    s32 i;

    switch (knight->aim) {
    case KNIGHT_AIM_POINT:
        g_MagicKnightWork->rot.vx = knight->pos.vx - knight->rot.vx;
        g_MagicKnightWork->rot.vy = knight->pos.vy - knight->rot.vy;
        g_MagicKnightWork->rot.vz = knight->pos.vz - knight->rot.vz;
        BattleMatrixFromDirection(&g_MagicKnightWork->rot, &g_MagicKnightWork->body);
        break;
    case KNIGHT_AIM_DIRECTION:
        g_MagicKnightWork->rot.vx = -knight->rot.vx;
        g_MagicKnightWork->rot.vy = -knight->rot.vy;
        g_MagicKnightWork->rot.vz = -knight->rot.vz;
        BattleMatrixFromDirection(&g_MagicKnightWork->rot, &g_MagicKnightWork->body);
        break;
    default:
        RotMatrixYXZ(&knight->rot, &g_MagicKnightWork->body);
        break;
    }
    RotMatrixYXZ(&knight->tilt, &g_MagicKnightWork->m);
    MulMatrix(&g_MagicKnightWork->body, &g_MagicKnightWork->m);
    g_MagicKnightWork->body.t[0] = knight->pos.vx;
    g_MagicKnightWork->body.t[1] = knight->pos.vy;
    g_MagicKnightWork->body.t[2] = knight->pos.vz;
    if (!(knight->flags & KNIGHT_IN_VIEW)) {
        BattleComputeRelativeMatrix(&knight->place, &g_MagicKnightWork->body, &g_MagicKnightWork->m);
        knight->scenePos.vx = g_MagicKnightWork->m.t[0];
        knight->scenePos.vy = g_MagicKnightWork->m.t[1];
        knight->scenePos.vz = g_MagicKnightWork->m.t[2];
        CompMatrix(&g_MagicView, &g_MagicKnightWork->m, &g_MagicKnightWork->body);
    }
    g_MagicKnightWork->scale.vx = g_MagicKnightWork->scale.vy = g_MagicKnightWork->scale.vz = knight->scale;
    ScaleMatrix(&g_MagicKnightWork->body, &g_MagicKnightWork->scale);
    SetFarColor(0xFF, 0xFF, 0xFF);
    g_MagicKnightRender.color = knight->fade;
    for (i = 0; i < knight->boneCount; i++) {
        RotMatrixYXZ(&knight->bones[i].rot, &g_MagicKnightWork->m);
        g_MagicKnightWork->m.t[0] = knight->bones[i].trans.vx;
        g_MagicKnightWork->m.t[1] = knight->bones[i].trans.vy;
        g_MagicKnightWork->m.t[2] = knight->bones[i].trans.vz;
        if (i == 0) {
            CompMatrix(&g_MagicKnightWork->body, &g_MagicKnightWork->m, &knight->bones[0].m);
        } else {
            CompMatrix(knight->bones[i].parentMatrix, &g_MagicKnightWork->m, &knight->bones[i].m);
        }
        g_MagicKnightRender.model = knight->boneModels[i];
        if (g_MagicKnightRender.model != NULL) {
            SetRotMatrix(&knight->bones[i].m);
            SetTransMatrix(&knight->bones[i].m);
            g_BattlePrim = BattleModelAddPrims(&g_MagicKnightRender, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
    if (!g_BattlePaused && knight->fade != 0) {
        BattleComputeRelativeMatrix(&g_MagicView, &g_MagicKnightWork->body, &g_MagicKnightWork->body);
        for (i = 0; i < 2; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawKnightSpark)];
            spark->pos.vx = g_MagicKnightWork->body.t[0] + (rand() % 400 - 200);
            spark->pos.vy = g_MagicKnightWork->body.t[1] + (rand() % 400 - 200);
            spark->pos.vz = g_MagicKnightWork->body.t[2] + (rand() % 400 - 200);
            spark->rot.vx = spark->rot.vy = 0;
            spark->rot.vz = rand();
        }
    }
}

void MagicStepKnightSkeleton(KnightModel* knight) {
    if (knight->animCursor != -1) {
        knight->animCursor =
            BattleModelReadAnimStream(knight->bones, knight->animCursor, knight->boneCount, (u8*)knight->animData);
        if (knight->animCursor == 0) {
            knight->animCursor = -1;
        }
    }
}

void MagicInitKnightSkeleton(KnightSkeletonInit* init, KnightModel* knight) {
    KnightBoneInit* bone = init->header.bones;
    s32 i;
    s32 count;
    u32 model;

    count = knight->boneCount = init->header.boneCount + 1;
    for (i = 0; i < count; i++) {
        knight->bones[i].parentMatrix = &knight->bones[bone->parent].m;
        knight->bones[i].trans.vx = knight->bones[i].trans.vy = 0;
        knight->bones[i].trans.vz = knight->boneLens[bone->parent];
        knight->boneLens[i] = bone->length;
        model = bone->model & 0x7FFFFFFF;
        if (model != 0) {
            // the file gives the place of a model in bytes from the skeleton
            knight->boneModels[i] = (s32*)&init->bytes[model];
        } else {
            knight->boneModels[i] = NULL;
        }
        bone++;
    }
}

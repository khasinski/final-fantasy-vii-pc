//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaShapeRotation;
extern SVECTOR g_SuperNovaCoverRotation;
extern ModelRenderDesc g_SuperNovaShape;
extern s32* g_SuperNovaShapeMesh;
extern s32* g_SuperNovaCoverMesh;
extern SVECTOR** g_SuperNovaKeyframes[];
extern s16 g_SuperNovaKeyframeStep;

void MagicDrawSuperNovaShape(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    SVECTOR spare; // Unused. The scale starts eight bytes after the matrix.
    VECTOR scale;
    s16 i;
    s16 frame;
    SVECTOR* vertex;
    SVECTOR* from;
    SVECTOR* to;
    SVECTOR* vertexPoint;
    SVECTOR* fromPoint;
    SVECTOR* toPoint;

    RotMatrixYXZ(&g_SuperNovaShapeRotation, &view);
    scale.vx = scale.vy = scale.vz = 16384;
    RotMatrixYXZ(&g_SuperNovaShapeRotation, &view);
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaShape.flags = 0;
    g_SuperNovaShape.model = g_SuperNovaShapeMesh;
    g_SuperNovaShape.color = 127 + ((rsin(effect->frame * 46) * 128) >> 12);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaShape, g_CurrentDb->ot, 12, g_BattlePrim);

    RotMatrixYXZ(&g_SuperNovaCoverRotation, &view);
    scale.vx = scale.vy = scale.vz = 15360;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_SuperNovaShape.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    g_SuperNovaShape.model = g_SuperNovaCoverMesh;
    g_SuperNovaShape.color = 0;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaShape, g_CurrentDb->ot, 12, g_BattlePrim);

    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        } else {
            frame = effect->frame / 3;
            from = *g_SuperNovaKeyframes[frame];
            vertex = (SVECTOR*)(g_SuperNovaShapeMesh + 1);
            // The normal path ends at 20, one frame before this direct copy.
            if (effect->frame == 21) {
                for (i = 0; i < 624; i++) {
                    vertexPoint = &vertex[i];
                    fromPoint = &from[i];
                    vertexPoint->vx = fromPoint->vx;
                    vertexPoint->vy = fromPoint->vy;
                    vertexPoint->vz = fromPoint->vz;
                }
            } else {
                g_SuperNovaKeyframeStep = effect->frame % 3;
                to = *g_SuperNovaKeyframes[effect->frame / 3 + 1];
                for (i = 0; i < 624; i++) {
                    vertexPoint = &vertex[i];
                    fromPoint = &from[i];
                    toPoint = &to[i];
                    vertexPoint->vx = fromPoint->vx + (toPoint->vx - fromPoint->vx) * g_SuperNovaKeyframeStep / 3;
                    vertexPoint->vy = fromPoint->vy + (toPoint->vy - fromPoint->vy) * g_SuperNovaKeyframeStep / 3;
                    vertexPoint->vz = fromPoint->vz + (toPoint->vz - fromPoint->vz) * g_SuperNovaKeyframeStep / 3;
                }
            }
        }
    }
}

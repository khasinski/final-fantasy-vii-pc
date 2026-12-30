//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaMorphRotation;
extern ModelRenderDesc g_SuperNovaMorph;
extern s32* g_SuperNovaMorphMesh;
extern SVECTOR* g_SuperNovaMorphSource;
extern SVECTOR* g_SuperNovaMorphTarget;
extern s16 g_SuperNovaMorphAmount;

void MagicDrawSuperNovaMorph(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    VECTOR scale;
    s32 frame = effect->frame;
    s16 extra;
    s16 step;
    s16 i;

    if (frame > 70) {
        frame = 70;
    }
    scale.vx = frame * 16384 / 70;
    scale.vy = frame * 16384 / 70;
    scale.vz = frame * 16384 / 70;
    extra = effect->frame - 70;
    if (extra > 0) {
        scale.vx += extra * 128;
        scale.vy += extra * 128;
        scale.vz += extra * 128;
    }
    RotMatrixZYX(&g_SuperNovaMorphRotation, &view);
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    if (effect->frame >= 85) {
        g_SuperNovaMorph.color = (effect->frame - 85) * 127 / 54 + 128;
    }
    g_SuperNovaMorph.model = g_SuperNovaMorphMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaMorph, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (effect->frame >= 70) {
            // Starting at zero, the weight stalls at 255 because the last half-step truncates.
            step = (256 - g_SuperNovaMorphAmount) / 2;
            if (step > 0) {
                SVECTOR* from = g_SuperNovaMorphSource;
                SVECTOR* to = g_SuperNovaMorphTarget;
                SVECTOR* vertex = (SVECTOR*)(g_SuperNovaMorphMesh + 1);
                g_SuperNovaMorphAmount += step;
                for (i = 0; i < 1080; i++) {
                    SVECTOR* fromPoint = &from[i];
                    SVECTOR* toPoint = &to[i];
                    SVECTOR* vertexPoint = &vertex[i];
                    vertexPoint->vx = fromPoint->vx + (((toPoint->vx - fromPoint->vx) * g_SuperNovaMorphAmount) >> 8);
                    vertexPoint->vy = fromPoint->vy + (((toPoint->vy - fromPoint->vy) * g_SuperNovaMorphAmount) >> 8);
                    vertexPoint->vz = fromPoint->vz + (((toPoint->vz - fromPoint->vz) * g_SuperNovaMorphAmount) >> 8);
                }
            }
        }
        if (++effect->frame == 139) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

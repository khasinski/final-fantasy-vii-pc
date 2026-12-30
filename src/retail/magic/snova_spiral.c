//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[3];
    s16 duration;
    s16 pad1C[2];
} HOST_SLOT SuperNovaSpiral;

extern SuperNovaSpiral g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaSpiralRotation;
extern VECTOR g_SuperNovaStartScale;
extern VECTOR g_SuperNovaEndScale;
extern ModelRenderDesc g_SuperNovaSpiral;
extern s32* g_SuperNovaSpiralMesh;

void MagicDrawSuperNovaSpiral(void) {
    SuperNovaSpiral* effect = CURRENT_EFFECT;
    MATRIX view;
    MATRIX direction;
    VECTOR scale;

    BattleMatrixFromDirection(&effect->velocity, &direction);
    g_SuperNovaSpiralRotation.vz = effect->frame * 32;
    RotMatrixYXZ(&g_SuperNovaSpiralRotation, &view);
    MulMatrix0(&direction, &view, &view);
    scale.vx = g_SuperNovaStartScale.vx +
               (g_SuperNovaEndScale.vx - g_SuperNovaStartScale.vx) * effect->frame / effect->duration;
    scale.vy = g_SuperNovaStartScale.vy +
               (g_SuperNovaEndScale.vy - g_SuperNovaStartScale.vy) * effect->frame / effect->duration;
    scale.vz = g_SuperNovaStartScale.vz +
               (g_SuperNovaEndScale.vz - g_SuperNovaStartScale.vz) * effect->frame / effect->duration;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaSpiral.model = g_SuperNovaSpiralMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaSpiral, g_CurrentDb->ot, 12, g_BattlePrim);

    g_SuperNovaSpiralRotation.vz = -effect->frame * 32;
    RotMatrixYXZ(&g_SuperNovaSpiralRotation, &view);
    MulMatrix0(&direction, &view, &view);
    scale.vx -= scale.vx / 3;
    scale.vy -= scale.vy / 3;
    scale.vz -= scale.vz / 3;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaSpiral.model = g_SuperNovaSpiralMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaSpiral, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == effect->duration) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

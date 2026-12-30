//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <libc.h>

extern SuperNovaParticle g_BattleEffectSlots[];
extern ModelRenderDesc g_SuperNovaCore;
extern s32* g_SuperNovaCoreMesh;

void MagicDrawSuperNovaCore(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    SuperNovaParticle* particle;
    MATRIX view;
    MATRIX spare; // Unused second matrix in the original stack frame.
    VECTOR scale;
    SVECTOR rotation;
    SVECTOR pos;
    s16 i;

    rotation.vx = effect->frame * 32;
    rotation.vy = effect->frame * 16;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &view);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaCore.model = g_SuperNovaCoreMesh;
    g_SuperNovaCore.flags = 0;
    g_SuperNovaCore.color = 128;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaCore, OT_BACK, 0, g_BattlePrim);

    rotation.vx = effect->frame * 32;
    rotation.vy = effect->frame * -32;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &view);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaCore.model = g_SuperNovaCoreMesh;
    g_SuperNovaCore.flags = MODEL_SEMI_TRANS;
    g_SuperNovaCore.color = 128;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaCore, &g_CurrentDb->ot[-8], 12, g_BattlePrim);

    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            particle = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaParticle)];
            rotation.vx = 0;
            rotation.vy = rand() % 2048 - 1024;
            rotation.vz = 0;
            RotMatrix(&rotation, &view);
            pos.vx = 0;
            pos.vy = 0;
            pos.vz = effect->scale / 2 + 500;
            ApplyMatrixSV(&view, &pos, &pos);
            particle->pos.vx = effect->pos.vx + pos.vx;
            particle->pos.vy = 0;
            particle->pos.vz = effect->pos.vz + pos.vz;
            pos.vx = 0;
            pos.vy = 0;
            pos.vz = 200;
            ApplyMatrixSV(&view, &pos, &particle->velocity);
        }
        effect->scale += 64;
        if (++effect->frame == 240) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

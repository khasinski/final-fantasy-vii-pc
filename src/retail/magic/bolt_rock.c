//! PSYQ=3.3 CC1=2.6.3

#include "bolt.h"

#ifndef ROCK_FADE_STEP
#define ROCK_FADE_STEP 512
#endif

extern ModelRenderDesc g_MagicRock;
extern ModelRenderDesc g_MagicRockShadow;
extern MATRIX g_MagicShadowMatrix;

// A rock and its shadow. A bounce leaves a quarter of its speed upwards and half of the rest; after the first it fades.
void MagicDrawRock(void) {
    MagicRockEffect* effect = (MagicRockEffect*)CURRENT_EFFECT;
    MATRIX m;
    VECTOR scale;
    SVECTOR rotation;

    if (effect->bounces <= 0) {
        g_MagicRock.flags = MODEL_DEPTH_CUE;
        g_MagicRock.color = 0;
    } else {
        g_MagicRock.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicRock.color = effect->frame * ROCK_FADE_STEP;
    }
    rotation.vx = effect->angle[0] * 16;
    rotation.vy = effect->angle[1] * 16;
    rotation.vz = effect->angle[2] * 16;
    RotMatrixYXZ(&rotation, &m);
    m.t[0] = effect->pos.vx;
    m.t[1] = effect->pos.vy;
    m.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&m, &scale);
    CompMatrix(&g_BattleWorldView.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicShadowMatrix.t[0] = effect->pos.vx;
    g_MagicShadowMatrix.t[1] = 0;
    g_MagicShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicShadowMatrix, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    g_MagicRockShadow.color = g_MagicRock.color;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRockShadow, g_CurrentDb->otShadow, 1, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->bounces > 0) {
            if (++effect->frame >= 0x1000 / ROCK_FADE_STEP) {
                effect->bounces = EFFECT_DONE;
                return;
            }
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 30;
        if (effect->pos.vy > 0) {
            effect->pos.vy = -effect->pos.vy;
            effect->velocity.vy = -effect->velocity.vy / 4;
            effect->velocity.vx >>= 1;
            effect->velocity.vz >>= 1;
            effect->bounces++;
            // A bug of the original: the bytes have no sign, so half of a spin below zero is almost half a turn.
            effect->spin[0] >>= 1;
            effect->spin[1] >>= 1;
            effect->spin[2] >>= 1;
        }
        effect->angle[0] += effect->spin[0];
        effect->angle[1] += effect->spin[1];
        effect->angle[2] += effect->spin[2];
    }
}

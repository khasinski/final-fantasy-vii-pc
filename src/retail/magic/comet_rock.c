//! PSYQ=3.3 CC1=2.6.3

#include "comet.h"

extern ModelRenderDesc g_MagicRock;
extern MATRIX g_MagicRockShadowMatrix;
extern ModelRenderDesc g_MagicRockShadow;
extern s32 g_MagicRockModel[];
extern s32 g_MagicRockModel2[];

// A tumbling chunk of rock that bounces twice and fades out. `startFrame` counts the bounces, `frame` the frames since
// the second one.
void MagicDrawRock(void) {
    MagicCometEffect* effect = CURRENT_EFFECT;
    MATRIX m;
    VECTOR scale;
    SVECTOR rotation;

    if (effect->shape == 0) {
        g_MagicRock.model = g_MagicRockModel;
    } else {
        g_MagicRock.model = g_MagicRockModel2;
    }
    if (effect->startFrame < 2) {
        g_MagicRock.flags = MODEL_DEPTH_CUE;
        g_MagicRock.color = 0;
    } else {
        g_MagicRock.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicRock.color = effect->frame * 512;
    }
    rotation.vx = effect->angle[0] << 4;
    rotation.vy = effect->angle[1] << 4;
    rotation.vz = effect->angle[2] << 4;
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
    g_MagicRockShadowMatrix.t[0] = effect->pos.vx;
    g_MagicRockShadowMatrix.t[1] = 0;
    g_MagicRockShadowMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicRockShadowMatrix, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRockShadow, g_CurrentDb->otShadow, 1, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->startFrame >= 2) {
            if (++effect->frame >= 8) {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 50;
        if (effect->pos.vy > 0) {
            effect->pos.vy = -effect->pos.vy;
            effect->velocity.vy = -effect->velocity.vy / 4;
            effect->velocity.vx >>= 1;
            effect->velocity.vz >>= 1;
            effect->startFrame++;
            // BUG: spin has no sign, so a backward one becomes a fast forward one instead of half as fast.
            effect->spin[0] >>= 1;
            effect->spin[1] >>= 1;
            effect->spin[2] >>= 1;
        }
        effect->angle[0] += effect->spin[0];
        effect->angle[1] += effect->spin[1];
        effect->angle[2] += effect->spin[2];
    }
}

//! PSYQ=3.3 CC1=2.6.3
#include "cosmo.h"

extern SpriteRenderDesc g_MagicGlint;
extern ModelRenderDesc g_MagicRock;
extern s32* g_MagicRockModels[4];

// Flashes in the orb where a streak has flown into it.
void MagicDrawGlint(void) {
    MagicCosmoEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicGlint.frameIndex = effect->frame == 0 ? 0 : 1;
    g_MagicGlint.color.r = g_MagicGlint.color.g = g_MagicGlint.color.b = 128 - effect->frame * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame == 8) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The first two models are the big ones.
void MagicDrawRock(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR rotation;
    MagicCosmoEffect* effect = CURRENT_EFFECT;

    scale.vx = scale.vy = scale.vz = effect->kind < 2 ? 0x800 : 0x2000;
    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRock.model = g_MagicRockModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 400;
        effect->angle += 256;
        if (++effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

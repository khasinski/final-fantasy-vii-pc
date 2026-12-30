//! PSYQ=3.3 CC1=2.6.3
#include "cho_kyu.h"

extern EffectPosSlot g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicCore;
extern ModelRenderDesc g_MagicLayer;
extern SVECTOR g_MagicLayerRotation;
VECTOR g_MagicLayerScale;
extern s32 g_MagicInnerLayer[];
extern s32 g_MagicOuterLayer[];

// The ball swells and shrinks, its two layers turn against each other.
void MagicDrawBall(void) {
    MATRIX matrix;
    MATRIX view;
    s32 scale;
    EffectPosSlot* effect = CURRENT_EFFECT;

    scale = (rsin(effect->frame * 51) * 2048 >> 16) * 128 + 0x1000;
    BattleSetBillboardMatrix(&effect->pos, (s16)scale, 0); // the cast is needed by the compiler
    g_MagicCore.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCore, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicLayerScale.vx = g_MagicLayerScale.vy = g_MagicLayerScale.vz = scale;
    g_MagicLayerRotation.vz = effect->frame * 256;
    RotMatrixYXZ(&g_MagicLayerRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicLayerScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicLayer.model = g_MagicInnerLayer;
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicLayer, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicLayerRotation.vz = -effect->frame * 256;
    RotMatrixYXZ(&g_MagicLayerRotation, &matrix);
    MulMatrix0(&g_MagicBurstBasis, &matrix, &matrix);
    ScaleMatrix(&matrix, &g_MagicLayerScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicLayer.model = g_MagicOuterLayer;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicLayer, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

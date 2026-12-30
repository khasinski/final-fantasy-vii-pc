//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

#ifndef MAGIC_LIFETIME
#define MAGIC_LIFETIME 20
#endif

extern EffectPosSlot g_BattleEffectSlots[];
extern SVECTOR g_MagicBurstRotation;
extern ModelRenderDesc g_MagicBurstModel;

// A flat ring that stands across the direction of g_MagicBurstBasis. It grows and fades: black from frame 16 on.
void MagicDrawBurst(void) {
    MATRIX transform;
    MATRIX view;
    VECTOR scale;
    EffectPosSlot* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicBurstRotation, &transform);
    MulMatrix0(&g_MagicBurstBasis, &transform, &transform);
    scale.vx = scale.vy = scale.vz = effect->frame * 1500;
    ScaleMatrix(&transform, &scale);
    transform.t[0] = effect->pos.vx;
    transform.t[1] = effect->pos.vy;
    transform.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &transform, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBurstModel.color = effect->frame * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurstModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused && ++effect->frame == MAGIC_LIFETIME) {
        effect->startFrame = EFFECT_DONE;
    }
}

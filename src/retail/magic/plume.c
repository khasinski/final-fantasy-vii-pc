//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

extern EffectPosSlot g_BattleEffectSlots[];
extern SVECTOR g_MagicPlumeRotation;
extern ModelRenderDesc g_MagicPlumeModel;

extern s32 g_MagicPlumeOuter[];
extern s32 g_MagicPlumeInner[];
extern s16 g_MagicPlumeFade; // what is left of the brightness: 8 at first, which is half of it

// The flash as an energy shot is fired: two models shoot out of the caster along the line of fire. They get longer and
// thinner for 20 frames and get darker in the last six. Used by hadoho, re_do and shaku (hado_update.c) and by cho_kyu.
void MagicDrawPlume(void) {
    MATRIX transform;
    MATRIX view;
    VECTOR scale;
    EffectPosSlot* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicPlumeRotation, &transform);
    MulMatrix0(&g_MagicBurstBasis, &transform, &transform);
    scale.vx = scale.vz = 16384 - effect->frame * 300;
    scale.vy = effect->frame * 900;
    ScaleMatrix(&transform, &scale);
    transform.t[0] = effect->pos.vx;
    transform.t[1] = effect->pos.vy;
    transform.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &transform, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPlumeModel.color = 4096 - g_MagicPlumeFade * 256;
    g_MagicPlumeModel.model = g_MagicPlumeOuter;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPlumeModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicPlumeModel.model = g_MagicPlumeInner;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPlumeModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= 13) {
            g_MagicPlumeFade--;
        }
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

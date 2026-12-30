//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "hit_draw.h"

#ifndef MAGIC_LIFETIME
#define MAGIC_LIFETIME 15
#endif
#ifndef PULSE_SCALE
#define PULSE_SCALE 2048
#define PULSE_GROWTH 600
#endif

extern EffectPosSlot g_BattleEffectSlots[];
extern SVECTOR g_MagicPulseRotation;
extern ModelRenderDesc g_MagicPulseModel;

// A disc that faces the camera, widens and fades: on a target as the attack reaches it, in cho_kyu where the caster
// begins to gather the energy. Used by daionpa, jammer, jammer2, sekika and toboe; the pulse_*.c change size or time.
void MagicDrawPulse(void) {
    MATRIX transform;
    MATRIX rotation;
    s32 flag;
    s16 i;
    EffectPosSlot* effect = CURRENT_EFFECT;

    for (i = 0; i < 3; i++) {
        transform.m[0][i] = transform.m[1][i] = transform.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)transform.t, &flag);
    transform.m[0][0] = transform.m[1][1] = transform.m[2][2] = PULSE_SCALE + effect->frame * PULSE_GROWTH;
    RotMatrixYXZ(&g_MagicPulseRotation, &rotation);
    MulMatrix(&transform, &rotation);
    SetRotMatrix(&transform);
    SetTransMatrix(&transform);
    SetFarColor(0, 0, 0);
    g_MagicPulseModel.color = effect->frame * 256;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPulseModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused && ++effect->frame == MAGIC_LIFETIME) {
        effect->startFrame = EFFECT_DONE;
    }
}

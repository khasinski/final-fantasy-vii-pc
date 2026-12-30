//! PSYQ=3.3 CC1=2.6.3
#include "seija.h"

extern SpriteRenderDesc g_MagicSpark;
extern ModelRenderDesc g_MagicPillar;
extern SVECTOR g_MagicPillarRotation;
extern s32 g_MagicPillarFan[];
extern s32 g_MagicPillarCone[];

void MagicDrawSpark(void) {
    MagicSwordEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicSpark.frameIndex = effect->kind;
    g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = 128 - effect->frame * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == 8) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A cone that stands on its tip and a fan that lies on the ground around it. They turn, widen and fade out while the
// cone gets lower.
void MagicDrawPillar(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    MagicSwordEffect* effect = CURRENT_EFFECT;

    g_MagicPillarRotation.vy = effect->frame * 512;
    RotMatrix(&g_MagicPillarRotation, &matrix);
    scale.vx = scale.vz = (rsin(effect->frame * 102) * 0x7F00) >> 12;
    scale.vy = 0x1800 - ((rsin(effect->frame * 102) * 0x1000) >> 12);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicPillar.color = effect->frame * 409;
    g_MagicPillar.model = g_MagicPillarFan;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicPillar.model = g_MagicPillarCone;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicPillar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdatePillar(void) {
    MagicSwordEffect* effect = CURRENT_EFFECT;
    MagicSwordEffect* pillar;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        pillar = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        pillar->pos.vx = effect->pos.vx;
        pillar->pos.vy = effect->pos.vy;
        pillar->pos.vz = effect->pos.vz;
    }
    if (++effect->frame == 12) {
        effect->startFrame = EFFECT_DONE;
    }
}

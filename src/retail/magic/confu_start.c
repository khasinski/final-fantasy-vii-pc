//! PSYQ=3.3 CC1=2.6.3

#include "confu.h"

// Puts the doll above the caster, on its way to the target.
void MagicBeginDoll(void) {
    MagicHopEffect* effect;
    SVECTOR head;
    SVECTOR rotation;
    MATRIX matrix;
    BattleModel* model;
    s32 count;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, g_MagicTarget);
    effect = (MagicHopEffect*)CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = (MagicHopEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDoll)];
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &effect->pos);
    model = &g_BattleModels[g_MagicCaster];
    BattleGetPartPosition(g_MagicCaster, model->boneIndices[PART_HEAD], &head);
    effect->pos.vy = head.vy - 0x460;
    effect->angle = g_BattleModels[g_MagicCaster].rootRot.vy;
    effect->radius = 0x460;
    effect->descent = DESCENT_SPEED;
    effect->state = HOP_APPEAR;
    effect->timer = 99; // not hit yet
    model = &g_BattleModels[g_MagicTarget];
    BattleGetPartPosition(g_MagicTarget, model->boneIndices[PART_HEAD], &g_MagicTargetHead);
    if (g_MagicTargetHead.vy >= 0) {
        g_MagicTargetHead.vy = -100;
    }
    if (g_MagicCaster != g_MagicTarget) {
        g_MagicHopDirection.vx = g_MagicTargetHead.vx - effect->pos.vx;
        g_MagicHopDirection.vy = 0;
        g_MagicHopDirection.vz = g_MagicTargetHead.vz - effect->pos.vz;
        VectorNormal(&g_MagicHopDirection, &g_MagicHopDirection);
    } else {
        rotation.vx = 0;
        rotation.vy = effect->angle;
        rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        ApplyMatrixLV(&matrix, &g_MagicForward, &g_MagicHopDirection);
    }
    g_MagicHopSpeed = 90;
    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    ApplyMatrixLV(&matrix, &g_MagicDollFront, &g_MagicDollFront);
}

// Variant 0 only shows the stars, with the doll above them; any other sends the doll to the target.
void MagicStartVariant(s32 targetMask, s32 caster, s32 variant) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    if (variant != 0) {
        BattleEffectRegister(MagicBeginDoll);
    } else {
        BattleEffectRegister(MagicBeginStars);
    }
    g_MagicTargets = targetMask;
    g_MagicCaster = caster;
}

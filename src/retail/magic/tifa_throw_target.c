//! PSYQ=3.3 CC1=2.6.3
#include "tifa_target.h"

VECTOR g_MagicDownDir;
VECTOR g_MagicTargetToCaster;
VECTOR g_MagicTargetToCasterDir; // never read
VECTOR g_MagicTargetBody;        // from its place on the ground to its head, seen from the side
VECTOR g_MagicTargetBodyDir;
VECTOR g_MagicThrowAxis;

// Where Tifa holds the target: a quarter of the way from one hand to the other.
#define UPDATE_HOLD_POS(point)                                                                                         \
    (point).vx = 0;                                                                                                    \
    (point).vy = 0;                                                                                                    \
    (point).vz = -100;                                                                                                 \
    MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &(point), &g_MagicTifaChargePos);             \
    BattleGetPartPosition(g_MagicCaster, TIFA_OTHER_HAND, &(point));                                                   \
    g_MagicTifaChargePos.vx += ((point).vx - g_MagicTifaChargePos.vx) / 4;                                             \
    g_MagicTifaChargePos.vy += ((point).vy - g_MagicTifaChargePos.vy) / 4;                                             \
    g_MagicTifaChargePos.vz += ((point).vz - g_MagicTifaChargePos.vz) / 4

// Meteodrive: turns the target head down about its head, which stays between Tifa's hands.
void MagicTifaThrowTarget(void) {
    SVECTOR point;
    SVECTOR rotated;
    SVECTOR pos;
    MATRIX mat;
    MATRIX unused; // the original reserves this space
    TifaTargetEffect* effect;
    s32 i;  // also the angle: the original has both in one variable
    s32 id; // also whether the target leans towards Tifa: then it is positive

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->target;
    if (effect->frame == 0) {
        SAVE_TARGET(effect->target);
        g_BattleModels[effect->target].rootRot.vy = g_BattleModels[effect->target].defaultRotY;
        LIFT_TARGET(effect->target, i)
    } else {
        if (effect->frame == 1) {
            UPDATE_HOLD_POS(point);
            BattleGetPartPosition(effect->target, g_BattleModels[effect->target].boneIndices[PART_HEAD],
                                  &g_MagicTargetHead);
            g_MagicDownDir.vx = 0;
            g_MagicDownDir.vy = 0x1000;
            g_MagicDownDir.vz = 0;
            g_MagicTargetBody.vx = 0;
            g_MagicTargetBody.vy = g_MagicTargetHead.vy - g_MagicTargetHome.vy;
            g_MagicTargetBody.vz = g_MagicTargetHead.vz - g_MagicTargetHome.vz;
            if (g_MagicTargetBody.vz == 0) {
                g_MagicTargetBody.vz = -1;
            }
            VectorNormal(&g_MagicTargetBody, &g_MagicTargetBodyDir);
            i = MagicGetRotationAxis(&g_MagicTargetBodyDir, &g_MagicDownDir, &g_MagicThrowAxis);
            g_MagicTargetToCaster.vx = g_BattleModels[g_MagicCaster].rootTrans.vx - g_MagicTargetHome.vx;
            g_MagicTargetToCaster.vy = g_BattleModels[g_MagicCaster].rootTrans.vy;
            g_MagicTargetToCaster.vz = g_BattleModels[g_MagicCaster].rootTrans.vz - g_MagicTargetHome.vz;
            VectorNormal(&g_MagicTargetToCaster, &g_MagicTargetToCasterDir);
            id = g_MagicTargetToCaster.vy * g_MagicTargetBody.vy + g_MagicTargetToCaster.vz * g_MagicTargetBody.vz;
            if (id <= 0) {
                g_MagicTargetMove.pad = 1;
                g_MagicThrowAxis.vx = -g_MagicThrowAxis.vx;
                g_MagicThrowAxis.vy = -g_MagicThrowAxis.vy;
                g_MagicThrowAxis.vz = -g_MagicThrowAxis.vz;
                i = 0x1000 - i;
            } else {
                g_MagicTargetMove.pad = 0;
            }
            effect->rotStep = i / 14;
        }
        // Left from debugging: the triangle counters of the battle are overwritten with coordinates.
        g_BattleTrianglesTested = g_MagicTargetHead.vx;
        g_BattleTrianglesDrawn = g_BattleModels[effect->target].rootTrans.vx;
        UPDATE_HOLD_POS(point);
        g_MagicTargetMove.vx = g_MagicTifaChargePos.vx - g_MagicTargetHead.vx;
        g_MagicTargetMove.vy = g_MagicTifaChargePos.vy - g_MagicTargetHead.vy;
        g_MagicTargetMove.vz = g_MagicTifaChargePos.vz - g_MagicTargetHead.vz;
        if (effect->frame < 15) {
            g_BattleModels[effect->target].rootRot.vx += effect->rotStep;
        }
        MagicRotateAboutAxis(g_BattleModels[effect->target].rootRot.vx, &mat, &g_MagicThrowAxis);
        point.vx = g_MagicTargetHead.vx - g_MagicTargetHome.vx;
        point.vy = g_MagicTargetHead.vy - g_MagicTargetHome.vy;
        point.vz = g_MagicTargetHead.vz - g_MagicTargetHome.vz;
        ApplyMatrixSV(&mat, &point, &rotated);
        pos.vx = g_MagicTargetHome.vx + point.vx - rotated.vx + g_MagicTargetMove.vx;
        pos.vy = g_MagicTargetHome.vy + point.vy - rotated.vy + g_MagicTargetMove.vy;
        pos.vz = g_MagicTargetHome.vz + point.vz - rotated.vz + g_MagicTargetMove.vz;
        g_BattleModels[effect->target].rootTrans = pos;
        MOVE_LINKED_MODELS(effect->target, i)
        if (effect->frame >= 47) {
            RESTORE_MODEL(effect->target, g_MagicTargetFlags)
            effect->startFrame = EFFECT_DONE;
            RESTORE_LINKED_MODELS(i, id)
        }
    }
    effect->frame++;
}

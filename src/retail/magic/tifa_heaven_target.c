//! PSYQ=3.3 CC1=2.6.3
#include "tifa_target.h"
#include "model_extent.h"

SVECTOR g_MagicTargetCenter;

// Final Heaven: throws the target up. It turns about its middle, falls down again and lands upside down, and the
// picture shakes. Models at the same place, the other parts of a large enemy, move with it.
void MagicTifaHeavenTarget(void) {
    SVECTOR offset;
    SVECTOR turned;
    SVECTOR pos;
    MATRIX matrix;
    TifaThrownEffect* effect;
    s32 i;
    s32 id;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->thrown;
    if (effect->frame == 0) {
        SAVE_TARGET(effect->target);
        LIFT_TARGET(effect->target, i)
        MagicGetModelExtent(effect->target, &g_MagicTargetHead.vx, &g_MagicTargetFeet.vx);
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &g_MagicTargetCenter);
        effect->rotXVel = rand() % 180 + 168;
        effect->rotZVel = rand() % 208 + 150;
        effect->velY = -(rand() % 100 + 650);
        effect->accelY = rand() % 14 + 38;
        g_MagicTargetMove.vy = g_MagicTargetHome.vy;
    } else {
        g_MagicTargetMove.vy += effect->velY;
        effect->velY += effect->accelY;
        effect->accelY += effect->accelY >> 4;
        g_BattleModels[effect->target].rootRot.vx += effect->rotXVel;
        g_BattleModels[effect->target].rootRot.vz += effect->rotZVel;
        // The root has the layout of a BattleModelSub. Reached as rootRot of the BattleModel, it gives other code.
        RotMatrixYXZ(&MODEL_ROOT(g_BattleModels[effect->target])->rot, &matrix);
        offset.vx = g_MagicTargetCenter.vx - g_MagicTargetHome.vx;
        offset.vy = g_MagicTargetCenter.vy - g_MagicTargetHome.vy;
        offset.vz = g_MagicTargetCenter.vz - g_MagicTargetHome.vz;
        ApplyMatrixSV(&matrix, &offset, &turned);
        pos.vx = g_MagicTargetHome.vx + offset.vx - turned.vx;
        pos.vy = g_MagicTargetHome.vy + offset.vy - turned.vy + g_MagicTargetMove.vy - g_MagicTargetCenter.vy;
        pos.vz = g_MagicTargetHome.vz + offset.vz - turned.vz;
        if (g_MagicTargetMove.vy < g_MagicTargetHome.vy) {
            if (effect->rotXVel != 0) {
                g_BattleModels[effect->target].rootTrans = pos;
            }
        } else if (effect->rotXVel != 0 && effect->rotZVel != 0) {
            g_BattleModels[effect->target].rootTrans = g_MagicTargetHome;
            // Original bug: frame 0 has put the highest point of the model into vx. Meteor Strike has it in vy, but
            // here vy is what an earlier attack left.
            g_BattleModels[effect->target].rootTrans.vy = g_MagicTargetHead.vy;
            g_BattleModels[effect->target].rootRot.vx = 0x800;
            g_BattleModels[effect->target].rootRot.vy = (effect->rotXVel + effect->rotZVel) << 2;
            g_BattleModels[effect->target].rootRot.vz = 0;
            effect->rotXVel = effect->rotZVel = 0;
            BattleQueueTargetImpact(effect->target);
        }
        if (effect->rotZVel < 6) {
            g_BattleWorldView.u.trans.vy = (effect->frame & 1) * 300;
            effect->rotZVel++;
        } else if (effect->rotZVel < 8 && !(effect->frame & 1)) {
            g_BattleWorldView.u.trans.vy = 0;
        }
        MOVE_LINKED_MODELS(effect->target, i)
        if (effect->frame >= 31) {
            g_BattleWorldView.u.trans.vy = 0;
            RESTORE_MODEL(effect->target, g_MagicTargetFlags)
            RESTORE_LINKED_MODELS(i, id)
            effect->startFrame = EFFECT_DONE;
        }
    }
    effect->frame++;
}

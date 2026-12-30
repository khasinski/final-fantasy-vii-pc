//! PSYQ=3.3 CC1=2.6.3
#include "tifa_target.h"

// Without the prototype of model_extent.h: the original passes the whole word of g_MagicLinkedModels.
void MagicGetModelExtent();

// Meteor Strike: Tifa grabs the target, jumps with it out of the picture and throws it down head first.
void MagicTifaCarryTarget(void) {
    SVECTOR point;  // while the models are saved: vx the highest and vz the lowest bone
    SVECTOR unused; // the original reserves this space
    TifaTargetEffect* effect;
    s32 i;
    s32 id;

    if (g_BattlePaused) {
        return;
    }
    effect = &CURRENT_EFFECT->target;
    if (effect->frame == 0) {
        MagicGetModelExtent(effect->target, &g_MagicTargetHead.vy, &g_MagicTargetFeet.vy);
        g_MagicCasterPos = g_BattleModels[g_MagicCaster].rootTrans;
        effect->riseSpeed = 840;
        effect->fallSpeed = 466;
        SAVE_TARGET(effect->target);
        LIFT_TARGET(effect->target, i)
        for (i = 0; i < g_MagicLinkedCount; i++) {
            MagicGetModelExtent(g_MagicLinkedModels[i], &point.vx, &point.vz);
            if (point.vx < g_MagicTargetHead.vy) {
                g_MagicTargetHead.vy = point.vx;
            }
            if (point.vz > g_MagicTargetFeet.vy) {
                g_MagicTargetFeet.vy = point.vz;
            }
        }
    } else {
        point.vx = 0;
        point.vy = 0;
        point.vz = -100;
        MagicGetBonePoint(&g_BattleModels[g_MagicCaster].bones[TIFA_HAND].m, &point, &g_MagicTifaChargePos);
        if (effect->frame >= 31) {
            if (effect->frame < 36) {
                g_BattleModels[g_MagicCaster].rootTrans.vy -= effect->riseSpeed;
                g_MagicTifaChargePos.vy -= effect->riseSpeed;
            } else if (effect->frame >= 48) {
                if (effect->frame < 57) {
                    g_BattleModels[g_MagicCaster].rootTrans.vy += effect->fallSpeed;
                }
            }
        }
        // Left from debugging: the triangle counters of the battle are overwritten with coordinates.
        g_BattleTrianglesTested = g_MagicTargetHome.vy;
        g_BattleTrianglesDrawn = g_MagicTargetFeet.vy;
        if (effect->frame >= 8) {
            if (effect->frame < 19) {
                g_BattleModels[effect->target].rootTrans = g_MagicTifaChargePos;
                g_BattleModels[effect->target].rootTrans.vy -= -g_MagicTargetHome.vy + g_MagicTargetFeet.vy;
            } else if (effect->frame < 45) {
                g_BattleModels[effect->target].rootTrans = g_MagicTifaChargePos;
                g_BattleModels[effect->target].rootTrans.vy -= -g_MagicTargetHome.vy + g_MagicTargetFeet.vy;
                g_BattleModels[effect->target].rootRot.vy = g_BattleWeaponModels[g_MagicCaster].bones[0].rot.vz;
                if (effect->frame == 30) {
                    g_BattleModels[effect->target].rootTrans.vy -= effect->riseSpeed;
                }
                if (effect->frame == 44) {
                    effect->pos = g_BattleModels[effect->target].rootTrans;
                    effect->pos.vy -= g_MagicTargetFeet.vy;
                    g_MagicTargetMove.vx = (g_MagicTargetHome.vx - g_BattleModels[effect->target].rootTrans.vx) / 5;
                    g_MagicTargetMove.vy = -g_BattleModels[effect->target].rootTrans.vy / 5;
                    g_MagicTargetMove.vz = (g_MagicTargetHome.vz - g_BattleModels[effect->target].rootTrans.vz) / 5;
                }
            } else if (effect->frame < 50) {
                effect->pos.vx += g_MagicTargetMove.vx;
                effect->pos.vy += g_MagicTargetMove.vy;
                effect->pos.vz += g_MagicTargetMove.vz;
                g_BattleModels[effect->target].rootTrans = effect->pos;
                g_BattleModels[effect->target].rootTrans.vy += g_MagicTargetHead.vy + g_MagicTargetFeet.vy;
                g_BattleModels[effect->target].rootRot.vx = 0x800;
            } else {
                g_BattleModels[effect->target].rootTrans = g_MagicTargetHome;
                g_BattleModels[effect->target].rootTrans.vy = g_MagicTargetHead.vy;
                g_BattleModels[effect->target].rootRot.vx = 0x800;
                g_BattleModels[effect->target].rootRot.vy += (60 - effect->frame) << 7;
            }
        }
        MOVE_LINKED_MODELS(effect->target, i)
        if (effect->frame >= 60) {
            g_BattleModels[g_MagicCaster].rootTrans.vy = g_MagicCasterPos.vy;
            RESTORE_MODEL(effect->target, g_MagicTargetFlags)
            RESTORE_LINKED_MODELS(i, id)
            effect->startFrame = EFFECT_DONE;
        }
    }
    effect->frame++;
}

//! PSYQ=3.3 CC1=2.6.3
#include "seija.h"
#include "hit_draw.h"

extern s16 g_MagicHit;
s16 g_MagicHitDelay;
SVECTOR g_MagicPoint;
SVECTOR g_MagicCasterPos;
s16 g_MagicTarget;
s16 g_MagicCaster;

// The caster appears next to one target after the other, facing it, and strikes: fifteen times in all.
void MagicUpdateSword(void) {
    MagicSwordEffect* effect = CURRENT_EFFECT;
    MagicSwordEffect* child;
    MATRIX matrix;
    SVECTOR rotation;
    s32 flag;
    BattleEvent* event;
    s16 angle;
    s16 radius;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (g_MagicHit < HIT_COUNT && effect->frame == g_MagicJumpFrames[g_MagicHit]) {
        g_MagicCaster = effect->caster;
        g_MagicTarget = g_BattleTargetSlots[g_MagicHit];
        copyVector(&g_MagicPoint, MODEL_POS(g_MagicTarget));
        angle = rand() % 4096;
        radius = g_BattleModels[g_MagicTarget].collisionRadius + 1500;
        g_MagicCasterPos.vx = g_MagicPoint.vx + ((rsin(angle) * radius) >> 12);
        g_MagicCasterPos.vy = 0;
        g_MagicCasterPos.vz = g_MagicPoint.vz + ((rcos(angle) * radius) >> 12);
        copyVector(MODEL_POS(effect->caster), &g_MagicCasterPos);
        setVector(MODEL_ROTATION(effect->caster), 0, angle, 0);
        g_MagicHitDelay = g_MagicHitFrames[g_MagicHit] - g_MagicJumpFrames[g_MagicHit];
        BattleSpawnTrail(&g_BattleModels[g_MagicCaster].bones[g_BattleModels[g_MagicCaster].boneIndices[PART_HAND]],
                         200, 0x208020, 4, g_MagicJumpFrames[g_MagicHit + 1] - g_MagicJumpFrames[g_MagicHit]);
    }
    if (g_MagicHitDelay > 0 && --g_MagicHitDelay == 0) {
        event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
        event->target = g_MagicTarget;
        event->u.hit = g_MagicHit;
        BattleSpawnKeyframeEffectOnUnitScaled(g_MagicTarget, 0x23, 0xC00);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
        BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
        child->kind = rand() % 3;
        for (i = 0; i < 30; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
            g_MagicPoint.vx = 0;
            g_MagicPoint.vy = 0;
            g_MagicPoint.vz = rand() % 200 + 200;
            rotation.vx = rand() % 4096;
            rotation.vy = rand() % 4096;
            rotation.vz = 0;
            RotMatrixZYX(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&g_MagicPoint, &child->velocity, &flag);
            child->kind = rand() % 3;
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePillar)];
        BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &child->pos);
        child->pos.vy = 0;
        g_AkaoCmd.opcode = AKAO_PLAY_TWO_SOUNDS;
        // Not a place: g_MagicPoint still holds the speed of the last spark.
        g_AkaoCmd.params[0] = BattlePositionToStereoPan(&g_MagicPoint);
        g_AkaoCmd.params[1] = SFX_SHURIKEN_CRIT;
        g_AkaoCmd.params[2] = 0x142;
        AkaoExec();
        g_BattlePrim = BattleAddScreenFlash(0x80, 0x80, 0x80);
        g_MagicHit++;
    }
    if (++effect->frame == 170) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

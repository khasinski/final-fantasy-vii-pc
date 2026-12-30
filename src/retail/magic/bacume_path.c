//! PSYQ=3.3 CC1=2.6.3
#include "bacume.h"

#define MOUTH_DISTANCE 2400 // from the caster
#define SUCTION_FRAMES 24
#define HIT_FRAME 20
#define PATH_FRAMES 30

SVECTOR g_MagicPathRotation;
SVECTOR g_MagicMouthOffset;
MATRIX g_MagicPathMatrix;
s16 g_MagicPathAngle;

// Opens the mouth between the caster and the target and draws light in from all around.
void MagicUpdatePath(void) {
    MagicSuctionEffect* effect = CURRENT_EFFECT;
    MagicSuctionEffect* child;
    s16 trails = MagicDrawTrails();
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_MagicPathRotation.vy = ratan2(effect->offset.vx - effect->pos.vx, effect->offset.vz - effect->pos.vz);
        g_MagicPathRotation.vx = g_MagicPathRotation.vz = 0;
        RotMatrixYXZ(&g_MagicPathRotation, &g_MagicPathMatrix);
        g_MagicPathMatrix.t[0] = g_MagicPathMatrix.t[1] = g_MagicPathMatrix.t[2] = 0;
        SetRotMatrix(&g_MagicPathMatrix);
        SetTransMatrix(&g_MagicPathMatrix);
        g_MagicMouthOffset.vx = 0;
        g_MagicMouthOffset.vy = 0;
        g_MagicMouthOffset.vz = MOUTH_DISTANCE;
        RotTransSV(&g_MagicMouthOffset, &g_MagicMouthOffset, &flag);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMouth)];
        child->pos.vx = effect->pos.vx + g_MagicMouthOffset.vx;
        child->pos.vy = effect->pos.vy + g_MagicMouthOffset.vy;
        child->pos.vz = effect->pos.vz + g_MagicMouthOffset.vz;
        child->rotation.vy = g_MagicPathRotation.vy + 2048;
        child->rotation.vx = child->rotation.vz = 0;
    }
    if (effect->frame > 0 && effect->frame < SUCTION_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStreak)];
        g_MagicPathAngle = rand() % 4096;
        child->offset.vx = (rcos(g_MagicPathAngle) * SUCTION_RADIUS) >> 12;
        child->offset.vy = (rsin(g_MagicPathAngle) * SUCTION_RADIUS) >> 12;
        child->offset.vz = SUCTION_DISTANCE;
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->rotation.vy = g_MagicPathRotation.vy;
        child->rotation.vx = child->rotation.vz = 0;
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            g_MagicPathAngle = rand() % 4096;
            child->offset.vx = (rcos(g_MagicPathAngle) * SUCTION_RADIUS) >> 12;
            child->offset.vy = (rsin(g_MagicPathAngle) * SUCTION_RADIUS) >> 12;
            child->offset.vz = SUCTION_DISTANCE;
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->rotation.vy = g_MagicPathRotation.vy;
            child->rotation.vx = child->rotation.vz = 0;
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleSpawnKeyframeEffectOnUnitScaled(effect->target, 0x31, 0x4000);
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame >= PATH_FRAMES && trails == 0) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

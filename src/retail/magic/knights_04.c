//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc4;
extern KnightTrailDesc g_MagicTrail4;
extern VectorWork* g_MagicKnight4Work;
s32 g_MagicKnight4Radius;
s32 g_MagicKnight4Angle;

void MagicSpawnSlashRing4(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc4, &pos);
}

s32 MagicUpdateKnight4(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 84, &g_MagicTrail4);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 52) {
            MagicSpawnImpactFromBone(knight);
            MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnSlashRing4);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 24) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_POINT;
                knight->rot.vx = 0;
                knight->rot.vy = -1000;
                knight->rot.vz = 10000;
            }
            ease = MagicEaseCamera((frame << 12) / 24, -0x3D0);
            g_MagicKnight4Radius = 3000;
            g_MagicKnight4Angle = LERP(0, -0x800, ease);
            knight->scale = ease;
            knight->fade = 0x1000 - ease;
        } else if ((frame -= 24) < 6) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
            }
            g_MagicKnight4Angle = -0x800;
            g_MagicKnight4Radius = 3000;
        } else if ((frame -= 6) < 54) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_DIRECTION;
                knight->rot.vx = 0 - knight->pos.vx;
                knight->rot.vy = -1000 - knight->pos.vy;
                knight->rot.vz = 10000 - knight->pos.vz;
            }
            ease = MagicEaseCamera((frame << 12) / 54, -0x3D0);
            g_MagicKnight4Angle = -0x800;
            g_MagicKnight4Radius = LERP(3000, -12000, ease);
            if (frame > 24) {
                ease = MagicEaseCamera(((frame - 24) << 12) / 30, -0x1FF); // never used
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        g_MagicKnight4Work->vector.vx = 0;
        g_MagicKnight4Work->vector.vy = -0x480;
        g_MagicKnight4Work->vector.vz = 0;
        RotMatrixYXZ(&g_MagicKnight4Work->vector, &g_MagicKnight4Work->matrix);
        g_MagicKnight4Work->vector.vx = (rcos(g_MagicKnight4Angle) * g_MagicKnight4Radius) >> 12;
        g_MagicKnight4Work->vector.vy = (rsin(g_MagicKnight4Angle) * g_MagicKnight4Radius) >> 12;
        g_MagicKnight4Work->vector.vz = 0;
        ApplyMatrixSV(&g_MagicKnight4Work->matrix, &g_MagicKnight4Work->vector, &g_MagicKnight4Work->vector);
        knight->pos.vx = g_MagicKnight4Work->vector.vx;
        knight->pos.vy = g_MagicKnight4Work->vector.vy - 1000;
        knight->pos.vz = g_MagicKnight4Work->vector.vz + 10000;
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}

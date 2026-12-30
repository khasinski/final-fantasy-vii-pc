//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc6A;
extern KnightRingDesc g_MagicRingDesc6B;
extern KnightTrailDesc g_MagicTrail6;
extern VectorWork* g_MagicKnight6Work;

void MagicSpawnSlashRing6(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc6A, &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc6B, &pos);
}

s32 MagicUpdateKnight6(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 48, &g_MagicTrail6);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 14) {
            MagicSpawnImpactFromBone(knight);
            MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnSlashRing6);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 7) {
            if (frame == 0) {
                knight->rot.vy = 0x900;
            }
        } else if ((frame -= 7) < 27) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
            }
        } else if ((frame -= 27) < 14) {
            ease = MagicEaseCamera((frame << 12) / 14, -0x1FF);
            knight->scale = LERP(0x1000, 0x10, ease);
            knight->fade = ease;
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        ease = MagicEaseCamera((effect->frame << 12) / 48, 0x1C0);
        g_MagicKnight6Work->vector.vx = 0x100;
        g_MagicKnight6Work->vector.vy = 0x100;
        g_MagicKnight6Work->vector.vz = 0;
        RotMatrixYXZ(&g_MagicKnight6Work->vector, &g_MagicKnight6Work->matrix);
        g_MagicKnight6Work->vector.vx = g_MagicKnight6Work->vector.vy = 0;
        g_MagicKnight6Work->vector.vz = LERP(-2000, 12000, ease);
        ApplyMatrixSV(&g_MagicKnight6Work->matrix, &g_MagicKnight6Work->vector, &g_MagicKnight6Work->vector);
        knight->pos.vx = g_MagicKnight6Work->vector.vx - 1500;
        knight->pos.vy = g_MagicKnight6Work->vector.vy;
        knight->pos.vz = g_MagicKnight6Work->vector.vz + 10000;
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}

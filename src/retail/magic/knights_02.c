//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDescB;
extern KnightTrailDesc g_MagicTrail2A;
extern KnightTrailDesc g_MagicTrail2B;
extern VectorWork* g_MagicKnight2Work;

void MagicSpawnSlashRingB(s32 actor) { MagicSpawnSlashRing(&g_MagicRingDescB, &g_MagicTargetPos[actor]); }

void MagicTriggerSlashRingB(void) {
    KnightEffect* effect = CURRENT_EFFECT;

    TRIGGER_SLASH_RINGS(effect, MagicSpawnSlashRingB);
}

// The knight comes from behind the targets, cuts and rushes past the camera.
void MagicUpdateKnight2(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 72, &g_MagicTrail2A);
        MagicSpawnSwordTrail(knight, 72, &g_MagicTrail2B);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 50) {
            MagicSpawnImpactFromBone(knight);
            BattleEffectRegister(MagicTriggerSlashRingB);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 56) {
            if (frame == 0) {
                effect->pos.vx = 0;
                effect->pos.vy = 5000;
                effect->pos.vz = 0;
                knight->rot.vx = 0x480;
                knight->rot.vy = 0x800;
                knight->rot.vz = 0x800;
            }
            if (frame < 40) {
                ease = MagicEaseCamera((frame << 12) / 40, -0x3D0);
                knight->fade = 0x1000 - ease;
            } else {
                knight->fade = 0;
            }
            t = (frame << 12) / 56;
            knight->scale = LERP(0x100, 0x1000, MagicEaseCamera(t, -0x3D0));
            ease = MagicEaseCamera(t, -0x3D0);
            effect->pos.vy = LERP(5000, -7000, ease);
        } else if ((frame -= 56) < 16) {
            t = (frame << 12) / 16;
            knight->fade = MagicEaseCamera(t, 0x1FF);
            knight->scale = LERP(0x1000, 0, MagicEaseCamera(t, 0x1FF));
            effect->pos.vy = LERP(-7000, -15000, MagicEaseCamera(t, 0x1FF));
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicKnight2Work->vector.vx = 0x380;
        g_MagicKnight2Work->vector.vy = 0x800;
        g_MagicKnight2Work->vector.vz = 0x800;
        RotMatrixYXZ(&g_MagicKnight2Work->vector, &g_MagicKnight2Work->matrix);
        ApplyMatrixSV(&g_MagicKnight2Work->matrix, &effect->pos, &knight->pos);
        applyVector(&knight->pos, 0, -500, 10000, +=);
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
}

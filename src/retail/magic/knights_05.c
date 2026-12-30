//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc5;
extern KnightTrailDesc g_MagicTrail5;

void MagicSpawnSlashRing5(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc5, &pos);
}

s32 MagicUpdateKnight5(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 56, &g_MagicTrail5);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 35) {
            MagicSpawnImpactFromBone(knight);
            MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnSlashRing5);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 15) {
            if (frame == 0) {
                knight->rot.vy = 0x800;
            }
            t = (frame << 12) / 15;
            knight->scale = MagicEaseCamera(t, -0x1FF);
            knight->fade = 0x1000 - t;
            ease = MagicEaseCamera(t, 0x1FF);
            knight->pos.vx = 2000;
            knight->pos.vy = LERP(5000, 0, ease);
            knight->pos.vz = 8000;
        } else if ((frame -= 15) < 41) {
            ease = MagicEaseCamera((frame << 12) / 41, -0x1FF);
            knight->pos.vx = LERP(2000, -1000, ease);
            knight->pos.vy = LERP(0, -2000, ease);
            knight->pos.vz = LERP(8000, 20000, ease);
            if (frame < 26) {
                if (frame == 0) {
                    knight->scale = 0x1000;
                    knight->fade = 0;
                }
            } else {
                t = frame - 26;
                ease = MagicEaseCamera((t << 12) / 15, -0x1FF);
                knight->scale = LERP(0x1000, 0, ease);
                knight->fade = ease;
            }
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}

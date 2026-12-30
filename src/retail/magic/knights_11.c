//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc11A;
extern KnightRingDesc g_MagicRingDesc11B;
extern KnightRingDesc g_MagicRingDesc11C;
extern SVECTOR g_MagicRingPos11C;
extern KnightTrailDesc g_MagicTrail11;
extern SVECTOR* g_MagicKnight11Pos;

void MagicSpawnSlashRing11(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc11A, &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc11B, &pos);
}

void MagicSpawnAllRings11(void) {
    MagicSpawnSlashRing(&g_MagicRingDesc11C, &g_MagicRingPos11C);
    MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnSlashRing11);
}

s32 MagicUpdateKnight11(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 72, &g_MagicTrail11);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 56) {
            MagicSpawnImpactFromBone(knight);
            MagicSpawnAllRings11();
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 18) {
            t = (frame << 12) / 18;
            ease = MagicEaseCamera(t, 0x3D0);
            g_MagicKnight11Pos->vx = 0;
            g_MagicKnight11Pos->vy = LERP(5000, -1000, ease);
            g_MagicKnight11Pos->vz = 3000;
            ease = MagicEaseCamera(t, 0x3D0);
            knight->scale = LERP(8, 0x1000, ease);
            knight->fade = 0x1000 - ease;
        } else if ((frame -= 18) < 38) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
            }
            g_MagicKnight11Pos->vx = 0;
            g_MagicKnight11Pos->vy = -1000;
            g_MagicKnight11Pos->vz = 3000;
        } else if ((frame -= 38) < 16) {
            t = (frame << 12) / 16;
            ease = MagicEaseCamera(t, -0x3D0);
            g_MagicKnight11Pos->vx = 0;
            g_MagicKnight11Pos->vy = LERP(-1000, -10000, ease);
            g_MagicKnight11Pos->vz = 3000;
            ease = MagicEaseCamera(t, -0x3D0);
            knight->scale = LERP(0x1000, 8, ease);
            knight->fade = ease;
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        knight->pos.vx = g_MagicKnight11Pos->vx;
        knight->pos.vy = g_MagicKnight11Pos->vy;
        knight->pos.vz = g_MagicKnight11Pos->vz + 10000;
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
